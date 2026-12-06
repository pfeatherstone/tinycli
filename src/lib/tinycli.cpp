#include <cassert>
#include <iomanip>
#include <vector>
#include <sstream>
#include <algorithm>
#include "tinycli.h"

namespace tinycli
{

//----------------------------------------------------------------------------------------------------------------

    std::string fmt(const auto&... v)
    {
        std::ostringstream ss;
        (ss << ... << v);
        return ss.str();
    }

//----------------------------------------------------------------------------------------------------------------

    std::string opt_str(const details::option& opt)
    {
        const auto& s = opt.short_option;
        const auto& l = opt.long_option;
        if      (s && l) return fmt('-', *s, ",--", *l);
        else if (s)      return fmt('-', *s);
        else if (l)      return fmt("--", *l);
        else assert("one or all of short and long options must be specified" == nullptr);
        return "";
    }

//----------------------------------------------------------------------------------------------------------------

    result parse (
        const size_t                     argc,
        const char* const                argv[],
        std::span<const details::option> options
    )
    {
        constexpr std::string_view help_opts[] = {"--help", "-h"};

        std::vector<bool> optseen(options.size(), false);

        for (size_t i{1} ; i < argc ; ++i)
        {
            std::string_view arg(argv[i]);

            // Check for help
            if (std::find(std::begin(help_opts), std::end(help_opts), arg) != std::end(help_opts))
                return {help, {}, {}};

            // Find option
            size_t pos{};

            for (; pos < options.size() ; ++pos)
            {
                // Check long option
                if (options[pos].long_option && arg.substr(0,2) == "--" && arg.substr(2) == *options[pos].long_option)
                    break;

                // Check short option
                if (options[pos].short_option && arg.size() == 2 && arg[0] == '-' && arg[1] == *options[pos].short_option)
                    break;
            }

            if (pos == options.size())
                return {option_not_found, {}, fmt(arg, " : invalid option")};
            
            const auto& opt = options[pos];

            // Check if option has already been visited
            if (optseen[pos])
                return {option_already_set, {}, fmt(opt_str(opt), " : already visited")};
        
            // If flag, simply set
            if (opt.is_flag)
            {
                std::errc res = opt.assign({}, opt.target);
                if (res != std::errc{})
                    return {option_assign_error_errc, res, fmt(opt_str(opt), " : ", std::make_error_code(res).message())};
            }
            // If option, parse
            else
            {
                // Check enough args follow option
                if ((i+1) >= argc)
                    return {option_missing_value, {}, fmt(opt_str(opt), " : missing value")};

                // Try set value
                std::errc res = opt.assign(argv[++i], opt.target);
                if (res != std::errc{})
                    return {option_assign_error_errc, res, fmt(opt_str(opt), " : ", std::make_error_code(res).message())};
            }            

            optseen[pos] = true;
        }

        // Check for required options not set
        for (size_t i{0} ; i < options.size() ; ++i)
            if (options[i].is_required && !optseen[i])
                return {option_required_missing, {}, fmt(opt_str(options[i]), " : missing")};

        return {none, {}, ""};
    }

//----------------------------------------------------------------------------------------------------------------

    std::string docs (
        std::string_view                 description,
        std::span<const details::option> options
    )
    {
        std::vector<std::string> strs;

        size_t maxsize{};
        for (const auto& opt : options)
        {
            strs.push_back(opt_str(opt));
            maxsize = std::max(maxsize, strs.back().size());
        }
        
        std::ostringstream ss;
        ss << "Usage : " << description << "\n\n";
        
        ss << std::left;
        for (size_t i{0} ; i < options.size() ; ++i)
            ss << std::setw(static_cast<int>(maxsize + 4)) << strs[i] << options[i].description << '\n';

        return ss.str();
    }

//----------------------------------------------------------------------------------------------------------------

}