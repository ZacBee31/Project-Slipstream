#include <algorithm>
#include <iostream>
#include <cstring>
#include "libslipstream_codec.h"
#include <random>
#include <iostream>

#include "csvParser.h"

constexpr size_t quoteSize{ 48 };

void TestWholeFrame()
{
    std::cout << "Whole frame test" << std::endl;
    FrameBuffer fb;
    std::cout << fb.size() << std::endl;
    constexpr std::array frame = {
        std::byte{0x03}, std::byte{0x00}, std::byte{0x01}, std::byte{0x01},
        std::byte{0xAA}, std::byte{0xBB}, std::byte{0xCC}
    };

    fb.appendBytes(frame);

    std::cout << fb.size() << std::endl;

    fb.getFrame();
    fb.popFrame();

    std::cout << fb.size() << std::endl;

}

void TestBuildingFrame()
{
    std::cout << "Building frame test" << std::endl;
    FrameBuffer fb;
    std::cout << fb.size() << std::endl;
    constexpr std::array frame = {
        std::byte{0x03}, std::byte{0x00}, std::byte{0x01}, std::byte{0x01},
        std::byte{0xAA}, std::byte{0xBB}, std::byte{0xCC}
    };

    for (size_t i{0}; i < frame.size(); ++i)
    {
        fb.appendBytes({&frame[i], 1});
        //std::cout << fb.size() << std::endl;

    }

    std::cout << fb.size() << std::endl;

    fb.getFrame();
    fb.popFrame();

    std::cout << fb.size() << std::endl;

}

void TestTwoFrame()
{
    FrameBuffer fb;
    constexpr std::array frame1 = {
        std::byte{0x03}, std::byte{0x00}, std::byte{0x01}, std::byte{0x01},
        std::byte{0xAA}, std::byte{0xBB}, std::byte{0xCC}
    };

    constexpr std::array frame2 = {
        std::byte{0x03}, std::byte{0x00}, std::byte{0x01}, std::byte{0x01},
        std::byte{0xAA}, std::byte{0xBB}, std::byte{0xCA}
    };

    for (size_t i{0}; i < frame1.size(); ++i)
    {
        fb.appendBytes({&frame1[i], 1});
        std::cout << fb.size() << std::endl;
    }

    for (size_t i{0}; i < frame2.size(); ++i)
    {
        fb.appendBytes({&frame2[i], 1});
        std::cout << fb.size() << std::endl;
    }

    const auto f1 = fb.getFrame();

    //std::cout << std::hex << std::to_integer<uint8_t>(f2) << std::dec << std::endl;
    for (size_t i{0}; i < frame1.size(); ++i)
    {
        std::cout << "byte: " << i << " " << std::hex << std::to_integer<size_t>(f1[i]) << std::endl;
    }
    std::cout << std::endl;
    fb.popFrame();

    const auto f2 = fb.getFrame();
    for (size_t i{0}; i < frame2.size(); ++i)
    {
        std::cout << "byte: " << i << " " << std::hex << std::to_integer<size_t>(f2[i]) << std::endl;
    }

}


void ByteExactEncoderTest()
{


    QuoteBody qb{};
    std::memcpy(qb.symbol, "SYNTH2", 6);
    qb.ts_ns = 34'200'160'000'000;
    qb.bid_qty = 200;
    qb.bid_px  = 2'484'800;
    qb.ask_qty = 150;
    qb.ask_px  = 2'485'300;

    std::array<std::byte, 64> buffer{};
    size_t bytesWritten = EncodeQuote(qb, buffer);


    for (size_t i{0}; i < bytesWritten; ++i)
    {
        std::cout << "byte: " << std::dec << i << " " << std::to_integer<size_t>(buffer[i]) << std::endl;
    }

}



void SplitTest()
{
    //this test places the first half of the first quote in the framebuffer
    //then tries to retrieve it but fails.
    //after this it places the second half of the first quote and the first
    //half of the second quote.
    //After that it attempts to get the frame again and succeeds this time.
    //It only grabs the first frame and leaves the first half of the second
    //quote in the buffer.
    //After getFrame() is called one more time, it retrieves the second frame.
    QuoteBody qb1{};
    std::memcpy(qb1.symbol, "SYNTH2", 6);
    qb1.ts_ns = 34'200'160'000'000;
    qb1.bid_qty = 200;
    qb1.bid_px  = 2'484'800;
    qb1.ask_qty = 150;
    qb1.ask_px  = 2'485'300;


    QuoteBody qb2{};
    std::memcpy(qb2.symbol, "SYNTH3", 6);
    qb2.ts_ns = 34'202'160'000'000;
    qb2.bid_qty = 200;
    qb2.bid_px  = 2'464'800;
    qb2.ask_qty = 151;
    qb2.ask_px  = 2'485'200;

    std::array<std::byte, 48> QB1buffer{};
    std::array<std::byte, 48> QB2buffer{};


    size_t quote1Size = EncodeQuote(qb1, QB1buffer);
    size_t quote2Size = EncodeQuote(qb2, QB2buffer);

    FrameBuffer fb{};

    fb.appendBytes({QB1buffer.data(), quote1Size/2});
    auto f1 = fb.getFrame();
    returnedFrame qb_ = decodeFrame(f1);
    if (std::holds_alternative<std::monostate>(qb_)) //will print "monostate" because only half of the first frame is there
    {
        std::cout << "monostate" << std::endl;
    }


    fb.appendBytes({QB1buffer.data() + quote1Size/2, quote1Size/2}); //pass second half of first frame
    fb.appendBytes({QB2buffer.data(), quote2Size/2});                //pass first half of second frame

    f1 = fb.getFrame();
    std::cout << fb.size() << std::endl;



    qb_ = decodeFrame(f1);
    if (std::holds_alternative<QuoteBody>(qb_))
    {
        QuoteBody qb1_ = std::get<QuoteBody>(qb_);
        std::cout << "decoded Symbol: " << qb1_.symbol << " Expected symbol: " << qb1.symbol << std::endl;
        std::cout << "decoded Time: " << qb1_.ts_ns << " Expected time: " << qb1.ts_ns << std::endl;
        std::cout << "decoded bid qty: " << qb1_.bid_qty << " Expected bid qty: " << qb1.bid_qty <<std::endl;
        std::cout << "decoded ask qty: " << qb1_.ask_qty << " Expected ask qty: " << qb1.ask_qty << std::endl;
        std::cout << "decoded bid price: " << qb1_.bid_px << " Expected bid price: " << qb1.bid_px << std::endl;
        std::cout << "decoded ask price: " << qb1_.ask_px << " Expected ask price: " << qb1.ask_px << std::endl;
    }
    else if (std::holds_alternative<std::monostate>(qb_))
    {
        std::cout << "monostate" << std::endl;
    }


    fb.popFrame();
    std::cout << fb.size() << std::endl;

    std::cout << std::endl;
    std::cout << "frame 2 test" << std::endl;

    fb.appendBytes({QB2buffer.data() + quote2Size/2, quote2Size/2}); //need to use more advanced printing and testing here. (std::format most likely)
    returnedFrame qb2returned = decodeFrame(f1);                     //also need to use CHECK() or asserts.
    if (std::holds_alternative<QuoteBody>(qb2returned))
    {
        QuoteBody qb2_ = std::get<QuoteBody>(qb2returned);
        std::cout << "decoded Symbol: " << qb2_.symbol << " Expected symbol: " << qb2.symbol << std::endl;
        std::cout << "decoded Time: " << qb2_.ts_ns << " Expected time: " << qb2.ts_ns << std::endl;
        std::cout << "decoded bid qty: " << qb2_.bid_qty << " Expected bid qty: " << qb2.bid_qty <<std::endl;
        std::cout << "decoded ask qty: " << qb2_.ask_qty << " Expected ask qty: " << qb2.ask_qty << std::endl;
        std::cout << "decoded bid price: " << qb2_.bid_px << " Exxpected bid price: " << qb2.bid_px << std::endl;
        std::cout << "decoded ask price: " << qb2_.ask_px << " Exxpected ask price: " << qb2.ask_px << std::endl;
        fb.popFrame();
        std::cout << fb.size() << std::endl;
    }

}


void RoundTripTest()
{
    QuoteBody qb1{};
    std::memcpy(qb1.symbol, "SYNTH2", 6);
    qb1.ts_ns = 34'200'160'000'000;
    qb1.bid_qty = 200;
    qb1.bid_px  = 2'484'800;
    qb1.ask_qty = 150;
    qb1.ask_px  = 2'485'300;
    std::array<std::byte, quoteSize> buf_;

    EncodeQuote(qb1, buf_);
    returnedFrame decodedBytes = decodeFrame(buf_);

    if (std::holds_alternative<QuoteBody>(decodedBytes))
    {
        QuoteBody qb1_ = std::get<QuoteBody>(decodedBytes);
        std::cout << "decoded Symbol: "    << qb1_.symbol   << " Expected symbol: "    << qb1.symbol << std::endl;
        std::cout << "decoded Time: "      << qb1_.ts_ns    << " Expected time: "      << qb1.ts_ns << std::endl;
        std::cout << "decoded bid qty: "   << qb1_.bid_qty  << " Expected bid qty: "   << qb1.bid_qty <<std::endl;
        std::cout << "decoded ask qty: "   << qb1_.ask_qty  << " Expected ask qty: "   << qb1.ask_qty << std::endl;
        std::cout << "decoded bid price: " << qb1_.bid_px   << " Expected bid price: " << qb1.bid_px << std::endl;
        std::cout << "decoded ask price: " << qb1_.ask_px   << " Expected ask price: " << qb1.ask_px << std::endl;

    }


}

void PriceParserHelper(std::string_view s, uint64_t& price)
{

    if (parsePrice(s, price))
    {
        std::cout << "Input price string, std::string: " << s << std::endl;
        std::cout << "Output price, uint64_t: " << price << std::endl;
        std::cout << std::endl;
    }
    else std::cout << "invalid input" << std::endl;
}



void PriceParserTests()
{
    std::string_view priceString{ "24.24" };
    uint64_t priceNum{ 0 };

    priceString = "24.2a";
    PriceParserHelper(priceString, priceNum);

    priceString = "87";
    PriceParserHelper(priceString, priceNum);

    priceString = "87.1243";
    PriceParserHelper(priceString, priceNum);

    priceString = "87.12435";
    PriceParserHelper(priceString, priceNum);

}



int main()
{
    //TestWholeFrame();
    //TestBuildingFrame();
    //TestTwoFrame();
    //ByteExactEncoderTest();
    //SplitTest();
    //RoundTripTest();
    PriceParserTests();

    return 0;
}