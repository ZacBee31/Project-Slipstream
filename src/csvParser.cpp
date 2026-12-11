//
// Created by zac on 11/26/26.
//
#include <cstddef>
#include <string_view>
#include "csvParser.h"
#include "types.h"
#include <cstring>
#include <cmath>
#include <system_error>
#include<optional>





    void stripPreamble(std::string_view& data_)
    {
        for (size_t i{0}; i < preambleLength; i++)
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

    bool parsePrice(const std::string_view priceText, uint64_t& price_)
    {

        const auto dotPoint = priceText.find('.');
        std::string_view fractional;
        std::string_view whole;

        if (dotPoint == std::string_view::npos)
        {
            fractional = "";
            whole = priceText;
        }
        else
        {
            fractional = priceText.substr(dotPoint + 1);
            whole = priceText.substr(0, dotPoint);
        }


        uint64_t wholeNum{ 0 };
        auto [ptr, ec] = std::from_chars(whole.data(), whole.data() + whole.size(), wholeNum);
        if (ec != std::errc{} || ptr != whole.data() + whole.size()) return false;


        uint64_t fractionalNum{ 0 };
        if (fractional != "")
        {
            auto [ptr_, ec_] = std::from_chars(fractional.data(), fractional.data() + fractional.size(), fractionalNum);
            if (ec_ != std::errc{} || ptr_ != fractional.data() + fractional.size()) return false;
        }

        for (size_t i{fractional.size()}; i < 4; i++)
        {
            fractionalNum *= 10;
        }

        wholeNum *= 10'000;
        price_ = wholeNum + fractionalNum;

        return true;
    }

    std::optional<QuoteBody> ParseQuote(const std::array<std::string_view, fields>& fields_)
    {
        QuoteBody qb{};
        const auto ts = std::chrono::duration_cast<std::chrono::nanoseconds>(parseTimestamp(fields_.at(0)));
        const uint64_t ts_ns = ts.count();
        qb.ts_ns = ts_ns;

        std::memcpy(qb.symbol, fields_.at(2).data(), fields_[2].size());

        if(!parsePrice(fields_.at(3), qb.bid_px)) return std::nullopt;

        std::from_chars(fields_.at(4).data(), fields_[4].data() + fields_[4].size(), qb.bid_qty);

        if (!parsePrice(fields_.at(5), qb.ask_px)) return std::nullopt;

        std::from_chars(fields_.at(6).data(), fields_[6].data() + fields_[6].size(), qb.ask_qty);

        return qb;
    }

    //09:30:00.190,T,SYNTH2,,,,,248.53,65,B example trade
    //Timestamp,Type,Symbol,BidPrice,BidQty,AskPrice,AskQty,Price,Qty,Aggressor
/*struct TradeBody
    {
        char symbol[12];
        uint64_t ts_ns;
        uint32_t qty;
        uint64_t px;
        char aggressor;
        int64_t id;
    };*/
    std::optional<TradeBody> ParseTrade(const std::array<std::string_view, fields>& fields_)
    {
        TradeBody tb{};

        tb.ts_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(parseTimestamp(fields_.at(0))).count();
        std::memcpy(tb.symbol, fields_.at(2).data(), fields_[2].size());

        uint64_t px{0};
        if (!parsePrice(fields_.at(7), px)) return std::nullopt;
        tb.px = px;

        if (fields_.at(9).empty()) return std::nullopt;
        tb.aggressor = *fields_.at(9).data();

        uint32_t qty{ 0 };
        auto [_,ec] = std::from_chars(fields_.at(8).data(), fields_[8].data() + fields_[8].size(), qty);
        tb.qty = qty;
        if (ec != std::errc()) return std::nullopt;



        return tb;
                    //need to finish tests for the codec
                    //need to study the specs more
                    //does body_len include the length of the frame?
                    //finish tradeEncoder
                    //start and finish decoder

    }



