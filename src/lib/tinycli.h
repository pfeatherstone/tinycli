#pragma once

#include <concepts>
#include <system_error>
#include <utility>
#include <string>
#include <string_view>
#include <span>
#include <vector>
#include <charconv>
#include <optional>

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
            std::optional<char>             short_option{std::nullopt};
            std::optional<std::string_view> long_option{std::nullopt};
            std::string_view                description{};
            void*                           target{};
            bool                            is_required{};
            bool                            is_flag{};
            setter                          assign{};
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
    details::option value(char short_option, T& value, std::string_view description, bool is_required=false);

    template<value_type T> 
    details::option value(std::string_view long_option, T& value, std::string_view description, bool is_required=false);

    template<value_type T> 
    details::option value(char short_option, std::string_view long_option, T& value, std::string_view description, bool is_required=false);

//----------------------------------------------------------------------------------------------------------------

    template<value_type T> 
    details::option value(char short_option, std::vector<T>& value, std::string_view description, bool is_required=false);

    template<value_type T> 
    details::option value(std::string_view long_option, std::vector<T>& value, std::string_view description, bool is_required=false);

    template<value_type T> 
    details::option value(char short_option, std::string_view long_option, std::vector<T>& value, std::string_view description, bool is_required=false);

//----------------------------------------------------------------------------------------------------------------

    details::option flag(char short_option, bool& value, std::string_view description);
    details::option flag(std::string_view long_option, bool& value, std::string_view description);
    details::option flag(char short_option, std::string_view long_option, bool& value, std::string_view description);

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

    namespace details
    {
        template<class T> 
        inline option value(option opt, T& value)
        {
            opt.target  = &value;
            opt.is_flag = std::same_as<T,bool>;
            opt.assign  = [] ([[maybe_unused]] std::string_view arg, void* target) -> std::errc
            {
                auto& value = *static_cast<T*>(target);

                if constexpr (std::same_as<T, bool>)
                {
                    value = true;
                    return {};
                }

                else if constexpr (std::convertible_to<T, std::string_view>)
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
            };

            return opt;
        }

        template<class T>
        inline option value(option opt, std::vector<T>& values)
        {
            opt.target  = &values;
            opt.is_flag = false;
            opt.assign  = [] (std::string_view arg, void* target) -> std::errc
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
            };

            return opt;
        }
    }
    
//----------------------------------------------------------------------------------------------------------------

    template<value_type T> 
    inline details::option value(char short_option, T& value, std::string_view description, bool is_required)
    {
        return details::value({
            .short_option   = short_option,
            .description    = description,
            .is_required    = is_required
        }, value);
    }

    template<value_type T> 
    inline details::option value(std::string_view long_option, T& value, std::string_view description, bool is_required)
    {
        return details::value({
            .long_option    = long_option,
            .description    = description,
            .is_required    = is_required
        }, value);
    }

    template<value_type T> 
    details::option value(char short_option, std::string_view long_option, T& value, std::string_view description, bool is_required)
    {
        return details::value({
            .short_option   = short_option,
            .long_option    = long_option,
            .description    = description,
            .is_required    = is_required
        }, value);
    }

//----------------------------------------------------------------------------------------------------------------

    template<value_type T> 
    details::option value(char short_option, std::vector<T>& value, std::string_view description, bool is_required)
    {
        return details::value({
            .short_option   = short_option,
            .description    = description,
            .is_required    = is_required
        }, value);
    }

    template<value_type T> 
    details::option value(std::string_view long_option, std::vector<T>& value, std::string_view description, bool is_required)
    {
        return details::value({
            .long_option    = long_option,
            .description    = description,
            .is_required    = is_required
        }, value);
    }

    template<value_type T> 
    details::option value(char short_option, std::string_view long_option, std::vector<T>& value, std::string_view description, bool is_required)
    {
        return details::value({
            .short_option   = short_option,
            .long_option    = long_option,
            .description    = description,
            .is_required    = is_required
        }, value);
    }

//----------------------------------------------------------------------------------------------------------------

    inline details::option flag(char short_option, bool& value, std::string_view description)
    {
        return details::value({
            .short_option = short_option,
            .description  = description
        }, value);
    }

    inline details::option flag(std::string_view long_option, bool& value, std::string_view description)
    {
        return details::value({
            .long_option  = long_option,
            .description  = description
        }, value);
    }

    inline details::option flag(char short_option, std::string_view long_option, bool& value, std::string_view description)
    {
        return details::value({
            .short_option = short_option,
            .long_option  = long_option,
            .description  = description
        }, value);
    }

//----------------------------------------------------------------------------------------------------------------

}