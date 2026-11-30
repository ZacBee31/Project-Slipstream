#pragma once
#include <charconv>
#include <chrono>
#include <array>
#include <iostream>
namespace slipstream
{
    static constexpr size_t preambleLength{21};

    template<std::size_t N>
    std::size_t SplitFields(std::string_view line, std::array<std::string_view, N>& fields)
    {
        std::size_t n{0};
        while (n < N)
        {
            const auto comma = line.find(',');
            fields[n++] = line.substr(0, comma);
            line = line.substr(comma + 1);
        }
        return n;
    }




    inline std::chrono::milliseconds parseTimestamp(std::string_view timeInfo)
    {
        //09:30:00.003
        int h {0};
        int m {0};
        int s {0};
        int milliseconds {0};

        auto colon = timeInfo.find(':');
        std::from_chars(timeInfo.data(), timeInfo.data() + colon, h);

        colon = timeInfo.find(':');
        timeInfo = timeInfo.substr(colon + 1);
        std::from_chars(timeInfo.data(), timeInfo.data() + colon, m);

        timeInfo = timeInfo.substr(colon + 1);
        const auto dot = timeInfo.find('.');
        std::from_chars(timeInfo.data(), timeInfo.data() + dot, s);

        timeInfo = timeInfo.substr(dot + 1);
        const auto newLine = timeInfo.find('\n');
        std::from_chars(timeInfo.data(), timeInfo.data() + newLine, milliseconds);

        //m += (h * 3600000) + (m * 60000) + (s * 1000);

        //std::cout << m << std::endl;

        return std::chrono::hours{h} +
               std::chrono::minutes{m} +
               std::chrono::seconds{s} + std::chrono::milliseconds{milliseconds};



    }

}