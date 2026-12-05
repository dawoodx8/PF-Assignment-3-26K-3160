//Name: DAWOOD ABDUR REHMAN
//SECTION:BS SE 1-C
//Roll#26k-3160


#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define AREA 1
#define PERIMETER 2
#define DISTANCE 3

typedef struct {
    int type;
    float x,y;
} Dot;

typedef struct {
    int type;
    float x1,y1,x2,y2;
} Line;

typedef struct {
    int type;
    float x1,y1,x2,y2,x3,y3;
} Triangle;

typedef struct {
    int type;
    float x,y,width,height;
} Rectangle;

float calculateProperty(void *shapePtr, int propertyType) {
    int type = *(int*)shapePtr;

    switch(type) {
        case 0: {
            Dot *d = (Dot*)shapePtr;

            if(propertyType == DISTANCE)
                return sqrt(d->x*d->x + d->y*d->y);

            return 0;
        }

        case 1: {
            Line *l = (Line*)shapePtr;

            float dx = l->x2-l->x1;
            float dy = l->y2-l->y1;

            if(propertyType == PERIMETER)
                return sqrt(dx*dx + dy*dy);

            if(propertyType == DISTANCE)
                return sqrt(l->x1*l->x1 + l->y1*l->y1);

            return 0;
        }

        case 2: {
            Triangle *t = (Triangle*)shapePtr;

            float a = sqrt(pow(t->x2-t->x1,2) + pow(t->y2-t->y1,2));
            float b = sqrt(pow(t->x3-t->x2,2) + pow(t->y3-t->y2,2));
            float c = sqrt(pow(t->x1-t->x3,2) + pow(t->y1-t->y3,2));

            if(propertyType == PERIMETER)
                return a+b+c;

            if(propertyType == AREA)
                return fabs(t->x1*(t->y2-t->y3) +
                            t->x2*(t->y3-t->y1) +
                            t->x3*(t->y1-t->y2))/2;

            if(propertyType == DISTANCE)
                return sqrt(t->x1*t->x1 + t->y1*t->y1);

            return 0;
        }

        case 3: {
            Rectangle *s = (Rectangle*)shapePtr;

            if(propertyType == AREA)
                return s->width*s->width;

            if(propertyType == PERIMETER)
                return 4*s->width;

            if(propertyType == DISTANCE)
                return sqrt(s->x*s->x + s->y*s->y);

            return 0;
        }

        case 4: {
            Rectangle *r = (Rectangle*)shapePtr;

            if(propertyType == AREA)
                return r->width*r->height;

            if(propertyType == PERIMETER)
                return 2*(r->width+r->height);

            if(propertyType == DISTANCE)
                return sqrt(r->x*r->x + r->y*r->y);

            return 0;
        }
    }

    return 0;
}

int main() {
    void *shapes[5];

    Dot *d = malloc(sizeof(Dot));
    d->type = 0;
    d->x = 3;
    d->y = 4;
    shapes[0] = d;

    Line *l = malloc(sizeof(Line));
    l->type = 1;
    l->x1 = 0;
    l->y1 = 0;
    l->x2 = 3;
    l->y2 = 4;
    shapes[1] = l;

    Triangle *t = malloc(sizeof(Triangle));
    t->type = 2;
    t->x1 = 0;
    t->y1 = 0;
    t->x2 = 4;
    t->y2 = 0;
    t->x3 = 0;
    t->y3 = 3;
    shapes[2] = t;

    Rectangle *s = malloc(sizeof(Rectangle));
    s->type = 3;
    s->x = 0;
    s->y = 0;
    s->width = 5;
    s->height = 5;
    shapes[3] = s;

    Rectangle *r = malloc(sizeof(Rectangle));
    r->type = 4;
    r->x = 2;
    r->y = 3;
    r->width = 6;
    r->height = 4;
    shapes[4] = r;

    char *names[] = {"Dot","Line","Triangle","Square","Rectangle"};

    for(int i=0;i<5;i++) {
        printf("\n%s\n",names[i]);

        printf("Area: %.2f\n",calculateProperty(shapes[i],AREA));
        printf("Perimeter/Length: %.2f\n",calculateProperty(shapes[i],PERIMETER));
        printf("Distance: %.2f\n",calculateProperty(shapes[i],DISTANCE));
    }

    for(int i=0;i<5;i++) {
        free(shapes[i]);
    }

    return 0;
}
