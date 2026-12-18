# Terminal Renderer

Just a simple little rendering experiment, inspired by [Tsoding's video on software rendering in the terminal](https://www.youtube.com/watch?v=hKXsGZGeOic).\
I modified his source code, found [here](https://gist.github.com/rexim/fa2ee7351a519d4dfbcc414bde4f2400), to support rendering a single quad. I also refactored a lot of his code to use various structs (like `Point2D` and `Triangle`) for ease of use.\
Feel free to clone this repo and mess about with the code, if you want to do animations related to the colors or positions of the verticies, I recommend putting that code [here](src/main.c/#L120).\
I know there is a way to check if the point is any arbitrary number of triangles, but this was supposed to be small scale, so it isn't super important that I made it fully featured.

Usage:
```bash
./main
```

No special flags, just a simple little demo to pad my portfolio of random bullshit :P\
Please enjoy :)