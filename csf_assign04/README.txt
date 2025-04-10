CONTRIBUTIONS

TODO: write a brief summary of how each team member contributed to
the project.
Kyle:
    Wrote Code

Bella:
    Wrote Report


REPORT

TODO: add your report according to the instructions in the
"Experiments and analysis" section of the assignment description.


The table below shows the total elapsed ("real") time taken by the program for different threshold values:

|   Threshold   |   Real Time   |
|---------------|---------------|
| 2097152       | 0m0.371s      |
| 1048576       | 0m0.568s      |
| 524288        | 0m0.805s      |
| 262144        | 0m1.175s      |
| 131072        | 0m1.737s      |
| 65536         | 0m2.906s      |
| 32768         | 0m5.224s      |
| 16384         | 0m10.191s     |

We see that as the threshold decreases, the total real time increases. This is because the threshold controls when the parallel sort algorithm switches from parallel execution to sequential sorting.

High Threshold (2097152, 1048576):
- most of the sorting is done sequentially, since the threshold is so large that few or no parallel sort calls are made
- overhead from creating and managing multiple processes is very small, if any
- since the test dataset size is likely within this threshold, a straightforward sort without forking is fastest

Moderate Thresholds (524288 to 131072):
- the sort algorithm begins to divide the work into sub-tasks that can be executed in parallel
- with multiple cpu cores, these parallel tasks can run simultaneously, improving overall performance, but this is only effective if the overhead is worth the parallel gain (here we see that it is probably not)
- initially, real time increases slightly, as process creation overhead start to outweigh the benefits of parallelism

Low Threshold (65536 to 16384):
- the array is divided into many small pieces
- each small piece may be sorted in its own process, causing a lot of overhead probably due to
    - many process creations and also taking them down
    - memory duplication overhead
    - more competition for cpu resources
- the real times gets a lot higher now, which means that the program spends more time actually managing processes than actually sorting

In terms of pure runtime, the one with the highest threshold is the fastest, however, at threshold = 2097152, it's likely that no parallel sorting happened, so it just ran a fast sequential sort.
It doesn't really demonstrate benefits of parallel sorting. So I think the best threashold in the report is around 1048576 or 524288, where some paralleism kicks in but the total time is still relatively close to the fastest runtime. 

This behavior shows that more paralleism is not always better, and that its costs might exceed the computational savings. 

