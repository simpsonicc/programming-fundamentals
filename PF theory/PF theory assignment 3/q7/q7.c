#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
int type; // Always 0 for Dot
double x;
double y;
} Dot;
typedef struct {
int type; // Always 1 for Line
double x1, y1;
double x2, y2;
} line;

line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount);
double calculateProperty(void *shape);

int main(){
    FILE *fptr = fopen("point.txt", "r");
    if (fptr == NULL) return 0;

    int N;
    int count =0;
    fscanf(fptr, "%d", &N);

    Dot *arr = (Dot *)calloc(N, sizeof(Dot));

    for (int i =0; i<N; i++){
        arr[i].type = 0;
        fscanf(fptr, "%lf , %lf", &arr[i].x, &arr[i].y); //lf is a format specifier for double, Lf is for long double, , tells its to skip
        // otherwise when it reads x and tries to read y it will read that , which isnt a double. it by default only skips spaces and new lines, anything else should be specified
    }

    fclose(fptr);

    line *hull = computeConvexHull(arr, N, &count); // the return type is line, hull is allocated inside computeconvex funct
    double total = 0; // to calculate the perimeter

    for (int i =0; i<count; i++){
        total += calculateProperty(&hull[i]);
    }

    printf("Total Perimeter: %.4f\n", total);
    free(arr);
    free(hull);

    return 0;
}

line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount){ // takes the array of points and return array of lines that forms outer bound
    line *hull = (line *)calloc(n, sizeof(line));
    int left = 0; // to hold the index of the leftmost
    int count = 0; // total edges found

    for (int i =1; i<n; i++) {
        if (points[i].x < points[left].x) // to get the leftmost point of the hull, which will be the starting point
        left = i;
    }

    int p = left; // to travel all the way from leftmost point back to it
    while (count == 0 || (p !=left && count < n)) {
        int q = 0; // assumption that next point q is 0, if p is 0 then q is 1
        if (p == 0) q = 1;
        for (int i =0; i<n; i++){
            double cross = (points[q].x - points[p].x)*(points[i].y - points[p].y) - (points[q].y - points[p].y)*(points[i].x - points[p].x); // cross product
            if (cross < 0) {
                q = i; // going from p to q, if i is on the right side then q is the next next point found 
            }
        }

        hull[count].type = 1;
        hull[count].x1 = points[p].x;
        hull[count].y1 = points[p].y;
        hull[count].x2 = points[q].x;
        hull[count].y2 = points[q].y;
        count += 1;        
        p = q;
    }

    *hullEdgeCount = count;
    return hull;
}

double calculateProperty(void *shape){
    if (*(int *)shape == 1){
        line *l = (line *)shape;
        double len = sqrt((l->x2 - l->x1)*(l->x2 - l->x1) + (l->y2 - l->y1)*(l->y2 - l->y1)); // length between two points
        printf("(%.4f, %.4f) -> (%.4f, %.4f) | Length: %.4f\n", l->x1, l->y1, l->x2, l->y2, len);
        return len;
    }
    return 0;
}