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

