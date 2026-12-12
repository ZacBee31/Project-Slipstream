//
// Created by Zac Biviano on 11/13/26. 4:25PM
//


#include <iostream>
#include "libslipstream_codec.h"

#include <cstring>
#include <memory>
#include "types.h"
#include <variant>





    constexpr uint16_t fhSize{sizeof(FrameHeader)};
    constexpr uint8_t quoteType{1};
    constexpr uint8_t tradeType{1};
    constexpr uint8_t version{1};

    //need decode function

    returnedFrame decodeFrame(const std::span<const std::byte> bytes)
    {
        switch (bytes[2])
        {
        case static_cast<std::byte>(0x01):
            std::cout << "is a quote" << std::endl;
            return QuoteBody();
            break;
        case static_cast<std::byte>(0x10):
            std::cout << "is a trade" << std::endl;
            break;
        case static_cast<std::byte>(0x11):
            std::cout << "is a heartbeat" << std::endl;
            break;
        }
    }

    size_t EncodeQuote(const QuoteBody& qb, std::span<std::byte> buf)
    {
        const FrameHeader fh{sizeof(QuoteBody), quoteType, version};
        std::memcpy(buf.data(), &fh, fhSize);
        std::memcpy(buf.data() + fhSize, &qb, sizeof(qb));

        return sizeof(fh) + sizeof(qb);
    }

    size_t EncodeTrade(const TradeBody& tb, std::span<std::byte> buf)
    {
        const FrameHeader fh{sizeof(TradeBody), tradeType, version};
        std::memcpy(buf.data(), &fh, fhSize);
        std::memcpy(buf.data() + fhSize, &tb, sizeof(tb));

        return sizeof(fh) + sizeof(tb);

    }









