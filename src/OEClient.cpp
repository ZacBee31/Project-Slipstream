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
#include "orderbook.h"
#include "types.h"




int main()
{
    std::size_t commas{0};
    std::array<std::string_view, fields> fieldOutputs;
    MappedFile MarketDataFeed("QandT.csv");
    std::span<const char> data_ = MarketDataFeed.Data();
    std::string_view data(data_.data(), data_.size());
    auto newline = data.find('\n');
    std::string_view line = data.substr(0, newline);




    stripPreamble(data);
    auto newline_ = data.find('\n');

    std::string_view currLine(data.substr(0, newline_));
    SplitFields<fields>(currLine, fieldOutputs);
    std::chrono::milliseconds currTs = parseTimestamp(fieldOutputs[0]);
    std::chrono::milliseconds prevTs = currTs;
    std::chrono::steady_clock::time_point deadline = std::chrono::steady_clock::now();
    data = data.substr(newline_ +  1);

    int64_t tradesCounted{ 0 };
    std::optional<TradeBody> tb;

    while (!data.empty())
    {

        auto newline_ = data.find('\n');
        currLine = (data.substr(0, newline_));
        SplitFields<fields>(currLine, fieldOutputs);
        currTs = parseTimestamp(fieldOutputs[0]);

        if (fieldOutputs.at(1) == "T")
        {
            tradesCounted++; //any more sophisticated method for tradeID?
            tb = ParseTrade(fieldOutputs);
            if (!tb)
            {
                std::cout << "Parse trade failed" <<std::endl;
                deadline += currTs - prevTs;
                data = data.substr(newline_ +  1);
                prevTs = currTs;
                continue;
            }
            tb->id = tradesCounted;

            std::cout << "Trade found: " << "ID: " << tb->id << std::endl;
            std::cout << "Price: " << tb->px << std::endl;
            std::cout << "Quantity: " << tb->qty << std::endl;
            std::cout << "Timestamp: " << tb->ts_ns << std::endl;
            std::cout << "Aggressor: " << tb->aggressor << std::endl;
            std::cout << "Symbol: " << tb->symbol << std::endl;
            std::cout << std::endl; //should use std::format here

        }


        deadline += currTs - prevTs;
        std::this_thread::sleep_until(deadline); //this will all have to be refactored.
        prevTs = currTs;
        data = data.substr(newline_ +  1);

        //std::cout << currLine << std::endl;
    }


    return 0;
}

