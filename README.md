## Header only multitask lib
Yeah.. sometimes you need to do stuff effectively simultaniously. This is my solution for threadless multitasking. I wrote this purely for my own use and for fun & educational purposes.

### Run example
The lib itself is crossplatform but example is depending on `<sys/time.h>`
```bash
./build_example.sh && ./multitask_example
```

### TODO:
- [ ] There should be a que for the tasks to be runned.
- [ ] There should be multiple queues for priorization of the tasks.
