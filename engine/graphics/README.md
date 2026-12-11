Thread ownership

The graphics stack is not thread-safe. A graphics stack instance is owned by a single thread at any given time.

All operations on its texture heaps, texture databases, sprite databases and rendering resources must be performed by the owning thread.

Ownership may be transferred between threads provided that access is properly synchronised and the relevant OpenGL context requirements are satisfied.

Other threads should communicate with the owning thread through interthread messaging.