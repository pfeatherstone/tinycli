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

            // If this is an option, check there is an arg that follows for the value
            if (!(i < (argc-1)))
                return {option_missing_value, {}, fmt(opt.long_option, " : missing value")};

            // Try set value
            std::errc res = opt.assign(argv[i+1], opt.target);
            if (res != std::errc{})
                return {option_assign_error_errc, res, fmt(opt.long_option, " : ", std::make_error_code(res).message())};

            optseen[pos] = true;
            ++i;
        }

        // Check for required options not set
        for (size_t i{0} ; i < options.size() ; ++i)
            if (options[i].is_required && !optseen[i])
                return {option_required_missing, {}, fmt(options[i].long_option, " : missing")};

        return {none, {}, ""};
    }

//----------------------------------------------------------------------------------------------------------------

}