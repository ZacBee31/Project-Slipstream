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
#include "csvParser.h"
#include "MappedFile.h"

static constexpr size_t fields = 9;
using namespace slipstream;


void stripPreamble(std::string_view& data_)
{
    for (size_t i{0}; i < slipstream::preambleLength; i++)
    {
        auto newline = data_.find('\n');
        std::cout << data_.substr(0, newline) << std::endl;
        data_ = data_.substr(newline +  1);
    }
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
    std::cout << fieldOutputs[0] << std::endl;
    std::chrono::milliseconds currTs = parseTimestamp(fieldOutputs[0]);
    std::chrono::milliseconds prevTs = currTs;
    std::chrono::steady_clock::time_point deadline = std::chrono::steady_clock::now();
    data = data.substr(newline_ +  1);

    while (!data.empty())
    {
        auto newline_ = data.find('\n');
        std::string_view currLine(data.substr(0, newline_));
        SplitFields<fields>(currLine, fieldOutputs);
        //std::cout << fieldOutputs[0] << std::endl;
        currTs = parseTimestamp(fieldOutputs[0]);
        deadline += currTs - prevTs;
        std::this_thread::sleep_until(deadline); //this will all have to be refactored.
        prevTs = currTs;
        data = data.substr(newline_ +  1);
        std::cout << currLine << std::endl;
    }


    return 0;
}

