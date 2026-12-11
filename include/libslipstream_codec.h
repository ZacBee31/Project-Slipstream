//
// Created by Zac B on 11/13/26. 4:24PM
//

#ifndef SLIPSTREAM_LIBSLIPSTREAM_H
#define SLIPSTREAM_LIBSLIPSTREAM_H

#endif //SLIPSTREAM_LIBSLIPSTREAM_H

#include <iostream>
#include <span>
#include <variant>
#include <cstddef>
#include "types.h"


//MDClient->csvparser->structs->encode


/*struct QuoteBody
{
    char symbol[12];
    uint64_t ts_ns;
    uint32_t bid_qty;
    uint64_t bid_px;
    uint32_t ask_qty;
    uint64_t ask_px;
};*/


    std::span<std::byte> EncodeQuote(QuoteBody& qb, FrameHeader fh);

    std::variant<QuoteBody, TradeBody, SessionControlBody, HeartbeatBody> DecodeFrame(const std::span<const std::byte> bytes);

    size_t EncodeQuote(const QuoteBody& qb, std::span<std::byte> buf);





 

