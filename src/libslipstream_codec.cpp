//
// Created by Zac Biviano on 11/13/26. 4:25PM
//


#include <iostream>
#include "libslipstream_codec.h"
#include <memory>
#include "types.h"
#include <variant>




    using returnedFrame = std::variant<QuoteBody, TradeBody, SessionControlBody, HeartbeatBody>;

    //need decode function
    //need to move encode quote function here
    //encode function needs to add header

    returnedFrame DecodeFrame(const std::span<const std::byte> bytes)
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
        /*
            struct FrameHeader
            {
              uint16_t body_len;
              uint8_t msg_type;
              uint8_t version;
            };

            struct QuoteBody
            {
                char symbol[12];
                uint64_t ts_ns;
                uint32_t bid_qty;
                uint64_t bid_px;
                uint32_t ask_qty;
                uint64_t ask_px;
            };
         */

    //sizeof(FrameHeader) + sizeof(QuoteBody) = 4 + (12 + 8 + 4 + 8 + 4 + 8) = 48 Bytes
        //might be worth reordering to remove some padding



    }

    size_t EncodeQuote(const QuoteBody& qb, std::span<std::byte> buf)
    {


        return 0;
    }


    int main()
    {
        std::array<std::byte, 10> inputBytes;
        inputBytes[2] = static_cast<std::byte>(0x01);
        Decoder(inputBytes);



        return 0;
    }






