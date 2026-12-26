5 terms from ghosh ch1
Latency sensitive: an application in which high latency would make it very difficult or less powerful/useful
Latency critical: an application in which high latency would almost completely destroy the functionality or value and could lead to real world danger/loss
Tick to trade: the time it takes between receiving a packet of information from a stock exchange to sending an order request based on your trading engine
Throughput: how much 'work' is done in a certain amount of time. Different from latency which is how long it takes a specific process to complete
Statically typed language: a language which performs type checking at compile time, which catches bugs before a program runs, and a large reason Cpp is so fast

Add order np mpid attribution (copied from spec)
Name        Offset  Length  Value
Msg type    0       1       "A"
Stk locate  1       2       Int
Trckg num   3       2       Int
Timestamp   5       6       Int
Ord ref num 11      8       Int
B/s indctr  19      1       Alpha
Shares      20      4       Int
Stock       24      8       Alpha
Price       32      4       Price (4)


Messages from nasdaq

00000000: 000c 5300 0000 000a 0bdb 1c48 984f 0027  ..S........H.O.
0c means msg len 12. S means sys event msg. stock locate is always 0. tracking number is 0. Timestamp is 0a0bdb1c4898. event code 4f means O, the start of messages. H happened to appear because 48 represents an "H" even though 48 is part of the timestamp. The 0027 are the length of the next message, so 39 bytes. 

00000010: 52 0001 0000 0a4ab8e6c034 4120202020202020 4e 20 00000064 4e 43 5a20 50 4e 20 31 4e 00000000 4e
52 is R, for stock directory message. Locate code is 0001, so 1. Tracking number is 0000. Timestamp is 0a4ab8e6c034. Symbol is 4120202020202020. Market category is 4e or N for NYSE. Financial status is 20 so 'space' for not available. Round lot size is 00000064 or 100. Round lots only is 4e, N again for no order size restrictions. Issue classification is 43 or C for common stock. Issue subtype is 5a20 for Z for not applicable. Authenticity is 50 for P, live/production. Short sale threshold indicator is 4e for N for not restricted. IPO flag is 20 for space, not available. LULDReference price tier is 31 for 1 for tier 1 nms stocks and select etps. ETP flag is 4e for N, not an etp. Leverage factor is 00000000 for 0 leverage. Inverse indicator is 4e for N, not an inverse ETP.



COUNT TYPES OUTPUT
Total: 6562486
Leftover: 41
A 2739701
C 1
D 2581865
E 23889
F 169628
H 8831
I 116571
L 212640
P 6259
R 8841
S 2
U 293747
V 1
X 391679
Y 8831
Sum of counts: 6562486


Broke
- The length check in frame was backwards (< instead of >), so it would have stopped on good messages. I caught it by tracing a small buffer by hand.
- std::array doesn't turn into a pointer automatically like a C array does. I needed .data().
- I wrote test bytes as 41 instead of 0x41, which is a different byte.

Learned
- A span is a pointer plus a length, with no copying. The framer needs the length to know when to stop.
- A lambda is a function written inline, and [&] lets it change local variables. It replaces C's function pointer plus void *ctx.
- A template isn't fully checked until something calls it, so a clean build of framer.hpp alone proved little.
- Header functions need inline, and headers need #pragma once.

Decisions:  frame takes a function to run on each message, so count_types, the tests and the Day 4 parser can share one loop.