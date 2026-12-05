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

            // Find matching option
            const auto it = std::find_if(begin(options), end(options), [=](const auto& opt) {return arg == opt.long_option;});
            if (it == end(options))
                return {option_not_found, {}, fmt(arg, " : invalid option")};
            
            const auto  pos = std::distance(begin(options), it);
            const auto& opt = *it;

            // Check if option has already been visited
            if (optseen[pos])
                return {option_already_set, {}, fmt(opt.long_option, " : already visited")};
        
            // If flag, simply set
            if (opt.num_args == 0)
            {
                std::errc res = opt.assign({}, opt.target);
                if (res != std::errc{})
                    return {option_assign_error_errc, res, fmt(opt.long_option, " : ", std::make_error_code(res).message())};
            }
            // If option, parse
            else
            {
                // Check enough args follow option
                if (opt.num_args > argc - i - 1)
                    return {option_missing_value, {}, fmt(opt.long_option, " : missing value")};

                for (size_t k{}; k < opt.num_args ; ++k)
                {
                    // Try set value
                    std::errc res = opt.assign(argv[++i], opt.target);
                    if (res != std::errc{})
                        return {option_assign_error_errc, res, fmt(opt.long_option, " : ", std::make_error_code(res).message())};
                }
            }            

            optseen[pos] = true;
        }

        // Check for required options not set
        for (size_t i{0} ; i < options.size() ; ++i)
            if (options[i].is_required && !optseen[i])
                return {option_required_missing, {}, fmt(options[i].long_option, " : missing")};

        return {none, {}, ""};
    }

//----------------------------------------------------------------------------------------------------------------

    std::string docs (
        std::string_view                 description,
        std::span<const details::option> options
    )
    {
        size_t maxsize{};
        for (const auto& opt : options)
            maxsize = std::max(maxsize, opt.long_option.size());
        
        std::ostringstream ss;
        ss << "Usage : " << description << "\n\n";
        
        ss << std::left;
        for (const auto& opt : options)
            ss << std::setw(static_cast<int>(maxsize + 4))
               << opt.long_option 
               << ": " 
               << opt.description << '\n';

        return ss.str();
    }

//----------------------------------------------------------------------------------------------------------------

}