#include <string>
#include <array>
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
        tinycli::value("uri",           uri,              "SDR URI"),
        tinycli::value("sdr_bin",       sdr_profile_bin,  "ADRV profile bin file"),
        tinycli::value("sdr_json",      sdr_profile_json, "ADRV profile json file"),
        tinycli::flag ("lp",            enable_lp,        "Enable low-pass filter"),
        tinycli::value('f', "freq",     freq_hz,          "Frequency in Hz"),
        tinycli::value('g', "gain",     gain_db,          "Gain dB"),
        tinycli::flag ("lna",           enable_lna,       "Enable low noise amplifier"),
        tinycli::value('c', "channels", channels,         "RX channels"),
        tinycli::value("ip",            ip,               "Destination IP", true),
        tinycli::value("port",          port,             "Destination port", true),
        tinycli::value("protocol",      protocol,         "Network protocol/codec", true)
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

    std::printf (
        "uri:              %s\n"
        "sdr_profile_bin:  %s\n"
        "sdr_profile_json: %s\n"
        "enable_lna:       %s\n"
        "gain_db:          %g\n"
        "freq_hz:          %g\n"
        "enable_lp:        %s\n"
        "ip:               %s\n"
        "port:             %d\n"
        "protocol:         %d\n"
        "channels:         ",
        uri.c_str(),
        sdr_profile_bin.c_str(),
        sdr_profile_json.c_str(),
        enable_lna ? "true" : "false",
        gain_db,
        freq_hz,
        enable_lp ? "true" : "false",
        ip.c_str(),
        port,
        protocol
    );

    for (std::size_t i = 0; i < channels.size(); ++i)
        std::printf("%s%zu", i ? ", " : "", channels[i]);

    std::printf("\n");
    return 0;
}