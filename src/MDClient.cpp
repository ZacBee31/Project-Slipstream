//
// Created by zac on 11/17/26.
//

#include <iostream>
#include <string>
#include <filesystem>
#include <span>
#include <spanstream>
#include <array>
#include <string_view>
#include <thread>
#include <cstddef>
#include "csvParser.h"
#include "MappedFile.h"
#include "types.h"


using namespace slipstream;
static constexpr size_t encodedQuoteSize{42};

size_t EncodeQuote(const QuoteBody qb, std::array<std::byte, encodedQuoteSize> &encodedQuote)
{
   encodedQuote = reinterpret_cast<const std::array<std::byte, encodedQuoteSize>&>(qb);
    return encodedQuote.size();
}


int main()
{
    std::size_t commas{0};
    std::array<std::string_view, fields> fieldOutputs;
    MappedFile MarketDataFeed("QandT.csv");
    std::span<const char> data_ = MarketDataFeed.Data();
    std::string_view data(data_.data(), data_.size());
    auto newline = data.find('\n');
    std::string_view line = data.substr(0, newline);

    //Q,SYNTH3,87.37,55,87.49,50,,,



    stripPreamble(data);
    auto newline_ = data.find('\n');

    std::string_view currLine(data.substr(0, newline_));
    SplitFields<fields>(currLine, fieldOutputs);
    std::chrono::milliseconds currTs = parseTimestamp(fieldOutputs[0]);
    std::chrono::milliseconds prevTs = currTs;
    std::chrono::steady_clock::time_point deadline = std::chrono::steady_clock::now();
    data = data.substr(newline_ +  1);

    while (!data.empty())
    {
        auto newline_ = data.find('\n');
        currLine = (data.substr(0, newline_));
        SplitFields<fields>(currLine, fieldOutputs);
        currTs = parseTimestamp(fieldOutputs[0]);

        auto comma = data.find(',');
        data.remove_prefix(comma);

        if (fieldOutputs.at(1) == "Q")
        {
            QuoteBody qb = ParseQuote(fieldOutputs);
            std::array<std::byte, encodedQuoteSize>encodedQuoteBytes;
            std::cout << EncodeQuote(qb, encodedQuoteBytes) << std::endl;
        }


        deadline += currTs - prevTs;
        std::this_thread::sleep_until(deadline); //this will all have to be refactored.
        prevTs = currTs;
        data = data.substr(newline_ +  1);
        std::cout << currLine << std::endl;
    }


    return 0;
}

