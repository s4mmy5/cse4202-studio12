# Studio 12: Memory Management

## Required

1. Contributors:
    - Jonathan Rodriguez Gomez

2. Printing kernel memory information:

```
[  675.704487] kernel_memory: loading out-of-tree module taints kernel.
[  675.705067] Loaded kernel_memory module
[  675.705391] Hello from thread k_memory.
               nr_structs=2000
               kernel page_size=4096
               sizeof(datatype_t)=32
               datatype structs per page=128
```

3. Understanding the my_get_order helper:

Explanation of my_get_order:

my_get_order explanation: If input is 2^k, then we take ceil(log2(2^k - 1)), which is k. If input is 2^k + m where m is not a power of 2. Then we take ceil(log2(2^k + m)), which is k+1, this means that numbers that are powers of two are converted exactly to their log base 2, and numbers that are not powers of 2, get rounded up to the next power of 2 and taken their logarithm. ceil(log2(x)) is the output of right shifting x until there are no more ones in the expression. 

Testing kernel_memory.c with different values:

nr_structs=1000:
```
[  331.176060] Hello from thread k_memory.
               nr_structs=1000
               kernel page_size=4096
               size of struct=32
               number of structs per page=128
               number of pages needed=7
               order needed=3
```

nr_structs=2000:
```
[  219.963883] kernel_memory: loading out-of-tree module taints kernel.
[  219.964489] Loaded kernel_memory module
[  219.964790] Hello from thread k_memory.
               nr_structs=2000
               kernel page_size=4096
               size of struct=32
               number of structs per page=128
               number of pages needed=15
               order needed=4
```
nr_structs=4000:
```
[  251.478001] Unloaded kernel_memory module
[  251.533088] Loaded kernel_memory module
[  251.533394] Hello from thread k_memory.
               nr_structs=4000
               kernel page_size=4096
               size of struct=32
               number of structs per page=128
               number of pages needed=31
               order needed=5
```

4. Testing page to virtual memory conversion:

Output of `insmod kernel_memory.ko nr_structs=200`:
```
[ 1492.060212] Loaded kernel_memory module
[ 1492.060518] Hello from thread k_memory.
               nr_structs=200
               kernel page_size=4096
               size of struct=32
               number of structs per page=128
               number of pages needed=1
               order needed=0
[ 1492.060536] j=0, k=0, dt_array=0
```

5. Testing page integrity:

kernel_module.ko nr_structs=1000:
```
[ 2529.806465] Loaded kernel_memory module
[ 2533.179001] Hello from k_memory_exit.
               nr_structs=1000
               kernel page_size=4096
               size of struct=32
               number of structs per page=128
               number of pages needed=7
               order needed=3
[ 2533.179064] Succesfully unloaded kernel_memory module
```

kernel_module.ko nr_structs=10000:
```
[ 2542.095077] Loaded kernel_memory module
[ 2543.603465] Hello from k_memory_exit.
               nr_structs=10000
               kernel page_size=4096
               size of struct=32
               number of structs per page=128
               number of pages needed=78
               order needed=7
[ 2543.603921] Succesfully unloaded kernel_memory module
```

kernel_module.ko nr_structs=50000:
```
[ 2547.420041] Loaded kernel_memory module
[ 2552.743792] Hello from k_memory_exit.
               nr_structs=50000
               kernel page_size=4096
               size of struct=32
               number of structs per page=128
               number of pages needed=390
               order needed=9
[ 2552.745935] Succesfully unloaded kernel_memory module
```
