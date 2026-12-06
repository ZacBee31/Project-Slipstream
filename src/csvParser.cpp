//
// Created by zac on 11/26/26.
//
#include <cstddef>
#include <string_view>
#include "csvParser.h"
#include "types.h"
#include <cstring>


namespace slipstream
{

    /*template<std::size_t N>
    std::size_t SplitFields(std::string_view line, std::array<std::string_view, N>& fields)
    {
        std::size_t n{0};
        while (n < N)
        {
            const auto comma = line.find(',');
            fields[n++] = line.substr(0, comma);
            line = line.substr(comma + 1);
        }
        return n;*/


    void stripPreamble(std::string_view& data_)
    {
        for (size_t i{0}; i < slipstream::preambleLength; i++)
        {
            auto newline = data_.find('\n');
            std::cout << data_.substr(0, newline) << std::endl;
            data_ = data_.substr(newline +  1);
        }
    }

    std::chrono::milliseconds parseTimestamp(std::string_view timeInfo)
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


        //std::cout << m << std::endl;

        return std::chrono::hours{h} +
               std::chrono::minutes{m} +
               std::chrono::seconds{s} + std::chrono::milliseconds{milliseconds};



    }

    //Timestamp,Type,Symbol,BidPrice,BidQty,AskPrice,AskQty,Price,Qty,Aggressor
    /*struct QuoteBody
    {
        char symbol[12];
        uint64_t ts_ns;
        uint32_t bid_qty;
        uint64_t bid_px;
        uint32_t ask_qty;
        uint64_t ask_px;
    };*/
    QuoteBody ParseQuote(std::array<std::string_view, fields>& fields_)
    {
        QuoteBody qb{};
        auto ts = std::chrono::duration_cast<std::chrono::nanoseconds>(parseTimestamp(fields_.at(0))); //since this was computed in main already,
        uint64_t tsns_ = ts.count();                                                                   //we could just pass that same value in again
        qb.ts_ns = tsns_;                                                                              //and duration_cast it instead of function call
        std::memcpy(qb.symbol, fields_[2].data(), fields_[2].size());
        std::from_chars(fields_[3].data(), fields_[3].data() + fields_[3].size(), qb.bid_px);
        std::from_chars(fields_[4].data(), fields_[4].data() + fields_[4].size(), qb.bid_qty);
        std::from_chars(fields_[5].data(), fields_[5].data() + fields_[5].size(), qb.ask_px);
        std::from_chars(fields_[6].data(), fields_[6].data() + fields_[6].size(), qb.ask_qty);

        return qb;
    }


}


