#include <stdlib.h>

static void hueToRgb(unsigned int *c, float p, float q, float t) {
    if (t < 0.0f)
        t += 1.0f;
    if (t > 1.0f)
        t -= 1.0f;
    if (t < 0.166666)
        *c = (unsigned int) ((q + (p - q) * 6 * t) * 100);
    else if (t < 0.5)
        *c = (unsigned int) (p * 100);
    else if (t < 0.666666)
        *c = (unsigned int) ((q + (p - q) * (.666666 - t) * 6) * 100);
    else
        *c = (unsigned int) (q * 100);
}

void HSLToRGB(float H, float S, float L, int rgb[]) {

    unsigned int red, green, blue;
    float p, q;

    if (S == 0) {
        red = green = blue = (unsigned int) (L * 100);
    } else {
        p = L < .50 ? L * (1 + S) : L + S - (L * S);
        q = 2 * L - p;


        hueToRgb(&red, p, q, H + .33333f);

        hueToRgb(&green, p, q, H);

        hueToRgb(&blue, p, q, H - .33333f);


    }
    red = (unsigned int) (((((float) red) / 100) * 255) + 0.5);
    green = (unsigned int) (((((float) green) / 100) * 255) + 0.5);
    blue = (unsigned int) (((((float) blue) / 100) * 255) + 0.5);

    rgb[0] = red;
    rgb[1] = green;
    rgb[2] = blue;
}

int getRandomColor() {
    int rgb[3];
    float h = (float)rand() / (float)RAND_MAX ;

    HSLToRGB(h, 1, 0.5, rgb);
    return (rgb[0] * 255 + rgb[1]) * 255 + rgb[2];
}