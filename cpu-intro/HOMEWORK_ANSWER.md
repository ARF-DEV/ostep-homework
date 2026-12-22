1. Run process-run.py with the following flags: -l 5:100,5:100.
What should the CPU utilization be (e.g., the percent of time the
CPU is in use?) Why do you know this? Use the -c and -p flags to
see if you were right. -> CPU used 100% at a time, this is due to the 2 processes (5 instructions each) uses cpu all the time,
once the PID 0 DONE the control is transferred to the next ready process PID 1

2. Now run with these flags: ./process-run.py -l 4:100,1:0. These flags specify one process with 4 instructions (all to use the CPU), and one that simply issues an I/O and waits for it to be done. How long does it take to complete both processes? Use -c and -p
to find out if you were right. -> 11 time, 2 calls from io_run and io_done + 5 BLOCKED state (all this from PID 1) + 4 cpu instrction from PID 0

3. Switch the order of the processes: -l 1:0,4:100. What happens now? Does switching the order matter? Why? (As always, use -c and -p to see if you were right) -> 7 time, this is due to when PID 0 is BLOCKED the control is transferred to PID 1 due to it being in READY state, that makes PID 1 (4 time) to finished before the io done, so after io_done all the process already done

4. We’ll now explore some of the other flags. One important flag is -S, which determines how the system reacts when a process issues an I/O.
With the flag set to SWITCH ON END, the system will NOT switch to another process while one is doing I/O, instead waiting until the process is
completely finished. What happens when you run the following two processes (-l 1:0,4:100 -c -S SWITCH ON END), one doing I/O and the other doing CPU work? -> no, the process waits even if there are other READY process on BLOCKED

5. Now, run the same processes, but with the switching behavior set to switch to another process whenever one is WAITING for I/O
(-l 1:0,4:100 -c -S SWITCH ON IO). What happens now? Use -c and -p to confirm that you are right.
-> PID 0 transferred control when BLOCKED by IO to PID 1, resulting in both processes finished faster then on SWITCH_ON_END

6. One other important behavior is what to do when an I/O completes. With -I IO RUN LATER, when an I/O completes, the process that issued it is not necessarily run right away; rather, whatever was running at the time keeps running. What happens when you run this combination of processes? (./process-run.py -l 3:0,5:100,5:100,5:100 -S SWITCH ON IO -c -p -I IO RUN LATER) Are system resources being effectively utilized?
-> the on PID 0 BLOCKED all 3 other instructions only processes (PID 1, 2, 3) will run until finish, this left the OS with PID 0 with 2 more io calls and each io calls cost 7 time (2 from io_run and io_done 5 from the IO_LENGTH), the system resource will be more effectively utilized if before each of the cpu only PID run we run PID 0 until it call io, this would reduce 10 time the total due to 2 cpu only processes (PID 2, 3) would run and finished when PID 0 is BLOCKED

7. Now run the same processes, but with -I IO RUN IMMEDIATE set, which immediately runs the process that issued the I/O. How does this behavior differ? Why might running a process that just completed an I/O again be a good idea?
-> PID 0 is run immediately run after io_done, if there are process with high chance of IO calls it would be a good idea to do that IO calls before switching to other READY process so the BLOCKED time from IO will be used on other processes instead of waiting

8. Now run with some randomly generated processes using flags -s 1 -l 3:50,3:50 or -s 2 -l 3:50,3:50 or -s 3 -l 3:50, 3:50. See if you can predict how the trace will turn out. What happens when you use the flag -I IO RUN IMMEDIATE versus that flag -I IO RUN LATER? What happens when you use the flag -S SWITCH ON IO versus -S SWITCH ON END?
-> -I means the how would OS handle control transferred when IO_DONE, while -S means the how would OS handle control transferred when IO_RUN /
IO_START, on -S = SWITCH_ON_IO means to switch when there is an IO call, -S = SWITCH_ON_END means to wait rather than switch when there is an
IO call, on -I = IO_RUN_IMMEDIATE means if OS detected a IO_DONE on a running process then immediately switch to that process while -I =
IO_RUN_LATER means if there is an IO_DONE on a running process, continue the running process at that time, and marked the IO_DONE process with
READY.
