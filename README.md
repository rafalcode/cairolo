# cairolo

Stands of CAIRO LayOuts
although really it is about one particular layout which lends itself to neat block diagrams
which is a good way to show off tutorial or course content.

We could have say 4 main headings and for each of those we have 4 subheadings. But there is a strong aesthetic feel 
because headings which come 1st 3rd etc are postioned on left. WHile2nd 4th etc are positioned right. The lines are also curvy
so you can say it is an aesthetically pleasing table of contents.

simple layouts for Cairo
a bit harder than grid though,

m2.c is working properly and can be expanded.

m4.c also works.
it included the translation down and reflection.
However the points now go in a right to left way
sp the same drawset function can't be used.
The difference is not big, it's just changing the sign on the inneer garins in the x direction.

## p6.c: the full table of contents

p6.c brings it all together: the layout from p5.c, and the reading of a text file from gl2.c.
It draws any number of headings, alternating left and right, with curves joining one to the next.

```
make p6                       # build, render llm.roadmap to p6.png, and view with feh
./p6 output.png outline.txt   # render some other outline
```

If no outline is given, llm.roadmap is used. It needs pangocairo.

The outline is plain text. Groups are separated by blank lines, or by comment lines starting with #.
The first line of each group is the heading and the rest are its subheadings, however many there are:

```
1. The LLM Architecture
Architectural Overview
Tokenization

2. Pre-training models
Data Preparation
Distributed training
```

Blocks are all the same height, set by the heading with the most subheadings. The others have theirs
spread out evenly. The canvas grows in height to suit the outline. Text wraps and, if necessary, shrinks to fit its box.
A single word that's too long will still spill out, and a warning is printed.

The mirroring problem in m4.c is gone: drawbox() works out for itself which edge is the left one,
so the same code draws both the left and right versions.

Sizes, margins and the font are #defines at the top of p6.c. The font is FS Albert,
and if that's not installed, another is substituted.
