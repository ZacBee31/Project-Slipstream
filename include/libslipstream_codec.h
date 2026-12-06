//
// Created by Zac B on 11/13/26. 4:24PM
//

#ifndef SLIPSTREAM_LIBSLIPSTREAM_H
#define SLIPSTREAM_LIBSLIPSTREAM_H

#endif //SLIPSTREAM_LIBSLIPSTREAM_H

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <functional>
#include <string>
#include <iostream>
#include <span>
#include <cstddef>
#include "types.h"

/*
 * -Milestone 1 is to build the GCMD/1 and GCOE/1 serialisation layer,
 * and the two clients that feed it.
 * -These are the parts of the server that the clients connect to.
 * -Connects over TCP (UDP can be used for MD client).
 */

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


FrameHeader ParseData(std::string_view data);





 

