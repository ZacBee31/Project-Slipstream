#include <iostream>
#include "libslipstream_codec.h"
#include <iostream>



int main()
{
    std::array<std::byte, 10> inputBytes;
    inputBytes[2] = static_cast<std::byte>(0x01);
    DecodeFrame(inputBytes);

    return 0;
}