//
// Created by Zac Biviano on 11/13/26. 4:25PM
//


#include <iostream>
#include "libslipstream_codec.h"

#include <cstring>
#include <memory>
#include "types.h"
#include <variant>

#include "orderbook.h"


static constexpr uint16_t fhSize{sizeof(FrameHeader)};
    static constexpr uint8_t quoteType{0x01};
    static constexpr uint8_t tradeType{0x02};
    static constexpr uint8_t version{1};



    returnedFrame decodeFrame(const std::span<const std::byte> bytes)
    {
        if (bytes.size() < headerSize)
        {
            std::cout << "Received bytes smaller than header size" << std::endl;
            return std::monostate{};
        }

        switch (bytes[2])
        {
            default: return std::monostate{};

            case static_cast<std::byte>(quoteType):
                {
                    QuoteBody qb{};
                    if (bytes.size() != sizeof(QuoteBody) + headerSize) return std::monostate{};
                    std::memcpy(&qb, bytes.data() + headerSize, sizeof(QuoteBody));
                    return qb;
                }
            case static_cast<std::byte>(tradeType):
                {
                    TradeBody tb{};
                    if (bytes.size() != sizeof(TradeBody) + headerSize) return std::monostate{};
                    std::memcpy(&tb, bytes.data() + headerSize, sizeof(TradeBody));
                    return tb;
                }
            case static_cast<std::byte>(0x03):
                {
                    std::cout << "is a heartbeat" << std::endl;
                    return std::monostate{}; // leave this for now.
                }
        }
    }

    size_t EncodeQuote(const QuoteBody& qb, std::span<std::byte> buf)
    {
        const FrameHeader fh{.body_len = sizeof(QuoteBody), .msg_type = quoteType, .version = version};
        std::memcpy(buf.data(), &fh, fhSize);
        std::memcpy(buf.data() + fhSize, &qb, sizeof(qb));

        return sizeof(fh) + sizeof(qb);
    }

    size_t EncodeTrade(const TradeBody& tb, std::span<std::byte> buf)
    {
        constexpr FrameHeader fh{.body_len = sizeof(TradeBody), .msg_type = tradeType, .version = version};
        std::memcpy(buf.data(), &fh, fhSize);
        std::memcpy(buf.data() + fhSize, &tb, sizeof(tb));

        return sizeof(fh) + sizeof(tb);
    }


    void FrameBuffer::appendBytes(std::span<const std::byte> inputBytes)
    {
        for (const auto& byte : inputBytes)
        {
            buf_.push_back(byte);
        }
    }

    std::span<const std::byte> FrameBuffer::getFrame()
    {
        if (buf_.size() < headerSize)
        {
            std::cout << "Buffer data is smaller than header" << std::endl;
            return {};
        }

        size_t body_len = std::to_integer<size_t>(buf_[0]) | (std::to_integer<size_t>(buf_[1]) << 8);

        currFrameSize = + headerSize + body_len;

        if (buf_.size() < currFrameSize)
        {
            std::cout << "" << std::endl;
            return {};
        }

        return std::span(buf_).first(currFrameSize); //returns a span, so if the data is popped before it is used
                                                 //then this will be a dangling pointer

    }

    void FrameBuffer::popFrame()
    {
        buf_.erase((buf_.begin()), buf_.begin() + currFrameSize); //currFramSize can be stale.
        //buf_.shrink_to_fit();
    }













