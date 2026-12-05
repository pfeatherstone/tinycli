#include <string>
#include <tinycli.h>

int main(int argc, const char* const argv[])
{
    std::string         uri{"local:"};
    std::string         sdr_profile_bin;
    std::string         sdr_profile_json;
    bool                enable_lna{false};
    double              gain_db{34.0};
    double              freq_hz{351e6};
    std::vector<size_t> channels;
    bool                enable_lp{false};
    std::string         ip;
    int                 port{};
    int                 protocol{};

    const std::array options = {
        tinycli::value("--uri",      uri,              "SDR URI"),
        tinycli::value("--sdr_bin",  sdr_profile_bin,  "ADRV profile bin file"),
        tinycli::value("--sdr_json", sdr_profile_json, "ADRV profile json file"),
        tinycli::flag ("--lp",       enable_lp,        "Enable low-pass filter"),
        tinycli::value("--freq",     freq_hz,          "Frequency in Hz"),
        tinycli::value("--gain",     gain_db,          "Gain dB"),
        tinycli::flag ("--lna",      enable_lna,       "Enable low noise amplifier"),
        tinycli::value("--channels", channels,         "RX channels"),
        tinycli::value("--ip",       ip,               "Destination IP", true),
        tinycli::value("--port",     port,             "Destination port", true),
        tinycli::value("--protocol", protocol,         "Network protocol/codec", true)
    };
    auto res = tinycli::parse(argc, argv, options);
    if (res.code == tinycli::help)
    {
        printf("%s\n", tinycli::docs("example1", options).c_str());
        return 0;
    }
    else if (res.code)
    {
        printf("%s\n%s\n", res.error_message.c_str(), tinycli::docs("example1", options).c_str());
        return 1;
    }

    printf("All good\n");
    return 0;
}