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
#include <vector>
#include "types.h"


//MDClient->csvparser->structs->encode

    std::span<std::byte> EncodeQuote(QuoteBody& qb, FrameHeader fh);

    size_t EncodeQuote(const QuoteBody& qb, std::span<std::byte> buf);

    using returnedFrame = std::variant<QuoteBody, TradeBody, SessionControlBody, HeartbeatBody, std::monostate>;
    returnedFrame decodeFrame(const std::span<const std::byte> bytes);

    //potentially pass the message type as a template argument?
    class FrameBuffer
    {
    private:
        std::vector<std::byte> buf_; //this allocates! change to different data structure later
        size_t currFrameSize{};

    public:
        void appendBytes(std::span<const std::byte> inputBytes);
        std::span<const std::byte> getFrame();
        void popFrame();
        [[nodiscard]] size_t size() const { return buf_.size(); }

    };

    size_t EncodeTrade(const TradeBody& tb, std::span<std::byte> buf);






 

