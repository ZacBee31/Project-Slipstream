#include <iostream>
#include "libslipstream_codec.h"
#include <iostream>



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
    }

    std::cout << fb.size() << std::endl;

}


int main()
{
    //std::array<std::byte, 10> inputBytes;
    //inputBytes[2] = static_cast<std::byte>(0x01);
    //decodeFrame(inputBytes);
    TestWholeFrame();
    TestBuildingFrame();
    return 0;
}