TODO: names of team members and their contributions to the project
NOTE: This is only stating what we generally did, we both helped in all functions and help test code
and made changes accordingly to the code itself. 

Bella:
    Create the Structs:
        Cache, Set, Block
    Main Cache Functions:
        Reading In the Files
        Handling Load and Store
        Handling Hit/Miss
    Seperating the Files:

Kyle:
    Direct Cache Functions:
        Direct Load and Store
        Adding New Blocks To Sets
    Eviction Functions:
        Update FIFO and lru
        Evicting the block accordingly

Both:
    Generic Testing
    Memory Handling Testing
    Cycle Tracker


TODO (for MS3): best cache report

Direct-Mapped Cache:
    FIFO
        "Normal" Number of Sets:
        ./csim 256 1 16 write-allocate write-back fifo < gcc.trace
            Load hits: 298863
            Load misses: 19334
            Store hits: 185202
            Store misses: 12284
            Total cycles: 18954047

        Increase Number of Sets:
        ./csim 512 1 16 write-allocate write-back fifo < gcc.trace
            Load hits: 308018
            Load misses: 10179
            Store hits: 186206
            Store misses: 11280
            Total cycles: 14293363

        Increase Number of Bytes:
        ./csim 256 1 512 write-allocate write-back fifo < gcc.trace
            Load hits: 315135
            Load misses: 3062
            Store hits: 196765
            Store misses: 721
            Total cycles: 56634164

    LRU
        "Normal" Number of Sets:
        ./csim 256 1 16 write-allocate write-back lru < gcc.trace
            Load hits: 298863
            Load misses: 19334
            Store hits: 185202
            Store misses: 12284
            Total cycles: 18954047

        Increase Number of Sets:
        ./csim 512 1 16 write-allocate write-back lru < gcc.trace
            Load hits: 308018
            Load misses: 10179
            Store hits: 186206
            Store misses: 11280
            Total cycles: 14293363

        Increase Number of Bytes:
        ./csim 256 1 512 write-allocate write-back lru < gcc.trace
            Load hits: 315135
            Load misses: 3062
            Store hits: 196765
            Store misses: 721
            Total cycles: 56634164

Fully Associative Cache:
    FIFO:  
        "Normal" Number of Sets:
        ./csim 1 16 16 write-allocate write-back fifo < gcc.trace
            Load hits: 229708
            Load misses: 88489
            Store hits: 143148
            Store misses: 54338
            Total cycles: 92944413
        
        Increase Number of Bytes:
        /csim 1 16 512 write-allocate write-back fifo < gcc.trace
            Load hits: 302329
            Load misses: 15868
            Store hits: 194704
            Store misses: 2782
            Total cycles: 328729103
        
        Increase Number of Blocks:
        ./csim 1 32 16 write-allocate write-back fifo < gcc.trace
            Load hits: 272839
            Load misses: 45358
            Store hits: 174029
            Store misses: 23457
            Total cycles: 44759573

    LRU:
        "Normal" Number of Sets:
        ./csim 1 16 16 write-allocate write-back lru < gcc.trace
            Load hits: 234933
            Load misses: 83264
            Store hits: 160858
            Store misses: 36628
            Total cycles: 74642363
        
        Increase Number of Bytes:
        ./csim 1 16 512 write-allocate write-back lru < gcc.trace
            Load hits: 305693
            Load misses: 12504
            Store hits: 195472
            Store misses: 2014
            Total cycles: 243561943
        
        Increase Number of Blocks:
        ./csim 1 32 16 write-allocate write-back lru < gcc.trace
            Load hits: 282985
            Load misses: 35212
            Store hits: 179291
            Store misses: 18195
            Total cycles: 34073333

Set Associative Cache:
    FIFO:
        "Normal" Number of All Variables:
        ./csim 16 16 16 write-allocate write-back fifo < gcc.trace
            Load hits: 310877
            Load misses: 7320
            Store hits: 186992
            Store misses: 10494
            Total cycles: 13067623

        Increased Number of Sets:
        ./csim 32 16 16 write-allocate write-back fifo < gcc.trace
            Load hits: 313151
            Load misses: 5046
            Store hits: 187761
            Store misses: 9725
            Total cycles: 11201053
        
        Increased Number of Blocks Per Set:
        ./csim 16 32 16 write-allocate write-back fifo < gcc.trace
            Load hits: 313208
            Load misses: 4989
            Store hits: 187743
            Store misses: 9743
            Total cycles: 11183883
        
        Increased Bytes per Block:
        ./csim 16 16 32 write-allocate write-back fifo < gcc.trace
            Load hits: 314008
            Load misses: 4189
            Store hits: 192229
            Store misses: 5257
            Total cycles: 13404183

    LRU:
        "Normal" Number of All Variables:
        ./csim 16 16 16 write-allocate write-back lru < gcc.trace
            Load hits: 312951
            Load misses: 5246
            Store hits: 187632
            Store misses: 9854
            Total cycles: 11354203
        
        Increased Number of Sets:
        ./csim 32 16 16 write-allocate write-back lru < gcc.trace
            Load hits: 314233
            Load misses: 3964
            Store hits: 188076
            Store misses: 9410
            Total cycles: 10301143
        
        Increased Number of Blocks Per Set:
        ./csim 16 32 16 write-allocate write-back lru < gcc.trace
            Load hits: 314260
            Load misses: 3937
            Store hits: 188072
            Store misses: 9414
            Total cycles: 10293253

        Increased Bytes per Block:
        ./csim 16 16 32 write-allocate write-back lru < gcc.trace
            Load hits: 315083
            Load misses: 3114
            Store hits: 192482
            Store misses: 5004
            Total cycles: 11819543


Direct-Mapped and Fully Associative Cache:
    FIFO:
        "Normal" Number of Sets:
        ./csim 1 1 16 write-allocate write-back fifo < gcc.trace
            Load hits: 69728
            Load misses: 248469
            Store hits: 64520
            Store misses: 132966
            Total cycles: 217045849

    LRU:
        "Normal" Number of Sets:
        ./csim 1 1 16 write-allocate write-back lru < gcc.trace
            Load hits: 69728
            Load misses: 248469
            Store hits: 64520
            Store misses: 132966
            Total cycles: 217045849
        


"Best" Currently:
    Set Associative Cache:
        LRU:
            Increased Number of Sets:
            ./csim 32 16 16 write-allocate write-back lru < gcc.trace
                Load hits: 314233
                Load misses: 3964
                Store hits: 188076
                Store misses: 9410
                Total cycles: 10301143

Now we test between the three options between the types of writing:
    ./csim 32 16 16 write-allocate write-through lru < gcc.trace
        Load hits: 314233
        Load misses: 3964
        Store hits: 188076
        Store misses: 9410
        Total cycles: 25811369
    
    ./csim 32 16 16 no-write-allocate write-through lru < gcc.trace
        Load hits: 311197
        Load misses: 7000
        Store hits: 164410
        Store misses: 33076
        Total cycles: 23195617


From this, we have determined that the best writing orientation is write-allocate and write-back.

However, after some testing, we got our best cache orientation to be:
./csim 64 1024 4 write-allocate write-back lru < gcc.trace
    Total loads: 318197
    Total stores: 197486
    Load hits: 313766
    Load misses: 4431
    Store hits: 170130
    Store misses: 27356
    Total cycles: 3694383

For part (b), you’ll use the memory traces as well as your simulator to determine which cache configuration has
the best overall effectiveness. You should take a variety of properties into account: hit rates, miss penalties,
total cache size (including overhead), etc. In your README.txt, describe in detail what experiments you ran (and 
why!), what results you got (and how!), and what, in your opinion, is the best cache configuration of them all.

This has the lowest amount of total cycles, which indicates that it has the fewest misses and therefore the most 
optimal as it. My approached to finding the best cache was to divide and conquerer. We tested all the types of caches
that they are and by modifying each variable slightly, we can find the best cache. From there, we had a rough idea of where
the best cache could be. From this, we determined that it is within LRU. Then we tested the different types of writing of 
the hits and misses and found out that write-allocate write-back was the very best. Then, from there, we brute forced it using
the data that we had previously to find out that 64 sets with 1024 blocks in each set with 4 bytes to each block was the ideal
combination. This is also the cache that had the most total hits and lowest misses out of all the ones that we tested, which
means that out of the ones that we tested, this one is the best. 