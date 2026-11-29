#include <string>
#include <tinycli.h>

int main(int argc, const char* const argv[])
{
    std::string uri{"local:"};
    std::string sdr_profile_bin;
    std::string sdr_profile_json;
    // bool        enable_lna{false};
    double      gain_db{34.0};
    double      attn_spb_db{0};
    double      attn_fem_db{0};
    double      freq_hz{351e6};
    int         fsk_levels{};
    // bool        enable_lp{false};
    int         combine_type{2};
    int         debug{0};
    std::string ip;
    int         port{};
    int         protocol{};
    // bool        enable_zmq{false};
    // bool        enable_stream{false};

    const std::array options = {
        tinycli::value("--uri",      uri,              "SDR URI"),
        tinycli::value("--sdr_bin",  sdr_profile_bin,  "SDR profile bin file"),
        tinycli::value("--sdr_json", sdr_profile_json, "SDR profile json file"),
        tinycli::value("--fsk",      fsk_levels,       "FSK type: 2 == FSK2, 4 == FSK4"),
        tinycli::value("--comb",     combine_type,     "Combine type. 0 == PORTA, 1 == PORTB, 2 == SWITCH"),
        tinycli::value("--freq",     freq_hz,          "Frequency in Hz"),
        tinycli::value("--gain",     gain_db,          "(SDR) Gain dB"),
        tinycli::value("--attn_spb", attn_spb_db,      "(SPB) Attn dB (psemi 43705) (BARK only)"),
        tinycli::value("--attn_fem", attn_fem_db,      "(FEM) Attn dB (psemi 43705) (BARK only)"),
        tinycli::value("--log",      debug,            "Log level (0 == info, 1 == debug)"),
        tinycli::value("--ip",       ip,               "Destination IP", true),
        tinycli::value("--port",     port,             "Destination port", true),
        tinycli::value("--protocol", protocol,         "Network protocol/codec", true)
    };
    auto res = tinycli::parse(argc, argv, options);
    if (res.code == tinycli::help)
    {
        printf("Called for help\n");
        return 0;
    }
    else if (res.code)
    {
        printf("%s\n", res.error_message.c_str());
        return 1;
    }

    printf("All good\n");

    // po::options_description parser("bark_examples");
    // parser.add_options()
    //     ("fsk",         po::value(&fsk_levels)->default_value(4),       "FSK type: 2 == FSK2, 4 == FSK4")
    //     ("comb",        po::value(&combine_type)->default_value(2),     "Combine type. 0 == PORTA, 1 == PORTB, 2 == SWITCH")
    //     ("freq",        po::value(&freq_hz)->default_value(351e6),      "Frequency in Hz")
    //     ("gain",        po::value(&gain_db)->default_value(34.0),       "(SDR) Gain dB")
    //     ("attn_spb",    po::value(&attn_spb_db)->default_value(0.0),    "(SPB) Attn dB (psemi 43705) (BARK only)")
    //     ("attn_fem",    po::value(&attn_fem_db)->default_value(0.0),    "(FEM) Attn dB (psemi 43705) (BARK only)")
    //     ("lna",         po::bool_switch(&enable_lna),                   "Enable YARP LNA")
    //     ("lp",          po::bool_switch(&enable_lp),                    "Enable low-pass filter")
    //     ("log",         po::value(&debug)->default_value(0),            "Log level (0 == info, 1 == debug)")
    //     ("ip",          po::value(&ip)->required(),                     "Destination IP")
    //     ("port",        po::value(&port)->required(),                   "Destination port")
    //     ("protocol",    po::value(&protocol)->required(),               "Network protocol/codec")
    //     ("zmq",         po::bool_switch(&enable_zmq),                   "Enable ZMQ streaming. (protocol and port are ignored)")
    //     ("stream",      po::bool_switch(&enable_stream),                "Enabled streaming using --protocol");
    // if (!po_try_parse(parser, argc, argv)) return EXIT_FAILURE;

    return 0;
}