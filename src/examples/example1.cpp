#include <string>
#include <tinycli.h>

int main(int argc, const char* const argv[])
{
    std::string uri{"local:"};
    std::string sdr_profile_bin;
    std::string sdr_profile_json;
    bool        enable_lna{false};
    double      gain_db{34.0};
    double      attn_spb_db{0};
    double      attn_fem_db{0};
    double      freq_hz{351e6};
    int         fsk_levels{};
    bool        enable_lp{false};
    int         combine_type{2};
    int         debug{0};
    std::string ip;
    int         port{};
    int         protocol{};
    bool        enable_zmq{false};
    bool        enable_stream{false};

    const std::array options = {
        tinycli::value("--uri",      uri,              "SDR URI"),
        tinycli::value("--sdr_bin",  sdr_profile_bin,  "SDR profile bin file"),
        tinycli::value("--sdr_json", sdr_profile_json, "SDR profile json file"),
        tinycli::value("--fsk",      fsk_levels,       "FSK type: 2 == FSK2, 4 == FSK4"),
        tinycli::value("--comb",     combine_type,     "Combine type. 0 == PORTA, 1 == PORTB, 2 == SWITCH"),
        tinycli::flag ("--lp",       enable_lp,        "Enable low-pass filter"),
        tinycli::value("--freq",     freq_hz,          "Frequency in Hz"),
        tinycli::value("--gain",     gain_db,          "(SDR) Gain dB"),
        tinycli::value("--attn_spb", attn_spb_db,      "(SPB) Attn dB (psemi 43705) (BARK only)"),
        tinycli::value("--attn_fem", attn_fem_db,      "(FEM) Attn dB (psemi 43705) (BARK only)"),
        tinycli::flag ("--lna",      enable_lna,       "Enable YARP LNA"),
        tinycli::value("--log",      debug,            "Log level (0 == info, 1 == debug)"),
        tinycli::value("--ip",       ip,               "Destination IP", true),
        tinycli::value("--port",     port,             "Destination port", true),
        tinycli::value("--protocol", protocol,         "Network protocol/codec", true),
        tinycli::flag ("--zmq",      enable_zmq,       "Enable ZMQ streaming. (protocol and port are ignored)"),
        tinycli::flag ("--stream",   enable_stream,    "Enabled streaming using --protocol")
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