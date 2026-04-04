# cairolo
simple layouts for Cairo
a bit harder than grid though,

## m2.c
is working properly and can be expanded.

## m4.c
also works.
it included the translation down and reflection.
However the points now go in a right to left way
sp the same drawset function can't be used.
The difference is not big, it's just changing the sign on the inneer garins in the x direction.

## A note on the mirror affine trans.
What actually happens is that x is reversed. Actually htis same mind-switch you need when dealing with the y direction
which is always downwards in Cairo and I think very many graphics library
except in charts and graphs where it does upwards. So you have to treat x in the
same way when you apply a mirror affine.

## pcaim.c
this coes from another repo of mine, and I used to ffigure out positioning of text.
I have to admit Claude helped me refined and settle the question of the defautl
text positioning (actually like rectangles: Top Left).

## p5.c
incorporated text setting. Notice with the reverse draw, I have to position the text on the later point (j+1)
I say later in the mirror, but it's the earlier point reading rightwards.
