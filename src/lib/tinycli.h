#pragma once

#include <string>
#include <string_view>
#include <span>
#include <charconv>
#include <vector>

namespace tinycli
{
   
//----------------------------------------------------------------------------------------------------------------

    enum parse_error
    {
        none = 0,
        help,
        option_not_found,
        option_already_set,
        option_missing_value,
        option_assign_error_errc,
        option_required_missing
    };
    
//----------------------------------------------------------------------------------------------------------------

    namespace details
    {
        using setter = std::errc (*)(std::string_view, void*);

        struct option
        {
            std::string_view    long_option{};
            std::string_view    description{};
            void*               target{};
            bool                is_required{};
            bool                is_flag{};
            setter              assign{};
        };                    
    }

//----------------------------------------------------------------------------------------------------------------

    template<class T>
    concept value_type = 
        std::convertible_to<T, std::string_view> ||
        std::floating_point<T>                   ||
        (std::integral<T> && !std::same_as<T, bool>);  

//----------------------------------------------------------------------------------------------------------------

    template<value_type T> 
    details::option value (
        std::string_view long_option, 
        T&               value, 
        std::string_view description, 
        bool             is_required=false
    );

    details::option flag (
        std::string_view long_option,
        bool&            value,
        std::string_view description
    );

    template<value_type T>
    details::option value (
        std::string_view long_option,
        std::vector<T>&  values,
        std::string_view description, 
        bool             is_required=false
    );

//----------------------------------------------------------------------------------------------------------------

    struct result
    {
        parse_error code{none};
        std::errc   err{};
        std::string error_message{};
    };

//----------------------------------------------------------------------------------------------------------------

    result parse (
        const size_t                     argc,
        const char* const                argv[],
        std::span<const details::option> options
    );

    std::string docs (
        std::string_view                 description,
        std::span<const details::option> options
    );

//----------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------
// DEFINITIONS
//----------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------

    template<value_type T> 
    inline details::option value (
        std::string_view long_option, 
        T&               value, 
        std::string_view description, 
        bool             is_required
    )
    {
        using namespace details;

        return {
            .long_option = long_option,
            .description = description,
            .target      = &value,
            .is_required = is_required,
            .is_flag     = false,
            .assign = [] (std::string_view arg, void* target) -> std::errc
            {
                auto& value = *static_cast<T*>(target);

                if constexpr (std::convertible_to<T, std::string_view>)
                {
                    value = arg;
                    return {};
                }

                else
                {
                    T parsed{};
                    const auto end       = arg.data() + arg.size();
                    const auto [ptr, ec] = std::from_chars(arg.data(), end, parsed);
                    if (ec != std::errc{}) return ec;
                    else if (ptr != end)   return std::errc::invalid_argument;
                    value = parsed;
                    return {};
                }
            }
        };
    }

//----------------------------------------------------------------------------------------------------------------

    inline details::option flag (
        std::string_view long_option,
        bool&            value,
        std::string_view description
    )
    {
        using namespace details;

        return {
            .long_option = long_option,
            .description = description,
            .target      = &value,
            .is_required = false,
            .is_flag     = true,
            .assign      = [] (std::string_view, void* target) -> std::errc 
            {
                auto& value = *static_cast<bool*>(target);
                value = true;
                return {};
            }
        };
    }

//----------------------------------------------------------------------------------------------------------------

    template<value_type T>
    inline details::option value (
        std::string_view long_option,
        std::vector<T>&  values,
        std::string_view description, 
        bool             is_required
    )
    {
        using namespace details;

        return {
            .long_option = long_option,
            .description = description,
            .target      = &values,
            .is_required = is_required,
            .is_flag     = false,
            .assign = [] (std::string_view arg, void* target) -> std::errc
            {
                std::vector<T> tmp;

                while (true)
                {
                    const auto pos = arg.find(',');
                    const auto el  = arg.substr(0, pos);

                    if constexpr (std::convertible_to<T, std::string_view>)
                    {
                        tmp.emplace_back(el);
                    }
                    else
                    {
                        T parsed{};
                        const auto end       = el.data() + el.size();
                        const auto [ptr, ec] = std::from_chars(el.data(), end, parsed);
                        if (ec != std::errc{}) return ec;
                        else if (ptr != end)   return std::errc::invalid_argument;
                        tmp.push_back(parsed);
                    }

                    if (pos == std::string_view::npos)
                        break;

                    arg.remove_prefix(pos + 1);
                }

                auto& value = *static_cast<std::vector<T>*>(target);
                value = std::move(tmp);
                return {};
            }
        };
    }

//----------------------------------------------------------------------------------------------------------------

}