# Distance to a shape in a grayscale image

This C++ coursework project treats a black shape on a white background as a graph problem. Given a pixel, the program follows a path to the nearest point of the shape. It can also save a grayscale distance map.

Try the [included 9 × 9 image](res/petitCarre.pgm). Its central 3 × 3 square is black. Projecting the top-left pixel `(0, 0)` onto that square gives `(3, 3)`.

From the repository root, use GNU Make and a C++ compiler on Linux or WSL:

```sh
make
printf 'res/petitCarre.pgm\n3\n0\n0\n0\n' | ./tp9.out
```

The input loads the image, selects projection (option 3), enters the two coordinates, and exits (option 0). For interactive use, run `./tp9.out` and enter the same image path. Option 2 builds the distance image and option 1 saves it as a PGM file.

[graphe.cpp](src/graphe.cpp) starts Dijkstra's algorithm from every black pixel. Horizontal and vertical moves cost 2 and diagonal moves cost 3. The distance is a weighted grid distance. The image reader expects the plain-text P2 layout used by the example.

**Authors** — Mohamed SAIBI and El-Kaim HAMIDOUNI. [Course assignment](tp09Formes2D.pdf)
