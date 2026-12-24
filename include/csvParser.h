#pragma once
#include <charconv>
#include <chrono>
#include <array>
#include <iostream>
#include "types.h"

    static constexpr size_t preambleLength{ 21 };
    static constexpr size_t fields{ 10 };

    template<size_t N>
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


    std::chrono::milliseconds parseTimestamp(std::string_view timeInfo);

    void stripPreamble(std::string_view& data_);

    std::optional<QuoteBody> ParseQuote(const std::array<std::string_view, fields>& fields_);

    std::optional<TradeBody> ParseTrade(const std::array<std::string_view, fields>& fields_);

    bool parsePrice(const std::string_view price, uint64_t& price_);