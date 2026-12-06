//
// Created by Zac Biviano on 11/13/26. 4:25PM
//

#include <unordered_map>
#include <iostream>
#include <string>
#include <sys/mman.h>
#include <filesystem>
#include <fcntl.h>
#include <unistd.h>
#include <system_error>
#include <sys/stat.h>
#include <span>
#include <spanstream>
#include <functional>
#include <iterator>
#include <algorithm>
#include "libslipstream_codec.h"
#include "types.h"



std::span<std::byte> EncodeQuote(QuoteBody& qb, FrameHeader fh) //maybe std::variant?
{



}

int main()
{

   return 0;
}
