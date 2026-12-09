#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char *argv[]){
    if ((argc != 2) || (atoi(argv[1]) < 1)){ // atoi is ascii to integer, command line args are strings
        printf("Incorrect input\n");
        return 0;
    }
    int N = atoi(argv[1]);
    

    unsigned long long **arr = (unsigned long long **)calloc(3, sizeof(unsigned long long *));
    for (int i =0; i<3; i++){ // using a 2d array of 3 cols, for a, b, and their sum
        arr[i] = (unsigned long long *)calloc(1, sizeof(unsigned long long)); // starting with 1 col rn but will increase it using realloc as needed
    }

    int count = 0; // how many num are stored
    int cap = 1; // the space left
    int found = 0; 
    int limit = 12; // random num for iteration until n is reached
    int old = 0; // previous limit

    while (found < N){
    for (int i = 1; i<= limit; i++){ // picked 12 randomly cos the first taxicab found at max 12th cube value
        for (int j = (i > old ? i: old + 1); j<=limit; j++){ // j starts at whichever is bigger, if i, it starts at i or vice versa
            // arr[i][count] = 
            // for (int j = 0; j<count; j++){
            //     arr[i][j] = 
            // }
            if (count == cap){ // space is full so double the size of array
                cap = cap *2;
                for (int k = 0; k<3; k++){
                    arr[k] = (unsigned long long *)realloc(arr[k], sizeof(unsigned long long)*cap);
                }
            }
            arr[0][count] = i;
            arr[1][count] = j;
            arr[2][count] = (unsigned long long)(i*i*i) + (unsigned long long)(j*j*j);
            count += 1;

            for (int l =0; l<count-1; l++){ // total elements so far is count -1
                if (arr[2][l] == arr[2][count-1]){
                    found += 1;
                    printf("%d. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n", found, arr[2][count-1], arr[0][l], arr[1][l], arr[0][count-1], arr[1][count-1]);
                    break;
                }
            }
            if (found == N) break;
        }
    }
    
        old = limit; 
        limit = limit * 2;

}
    for (int i = 0; i<3; i++){
        free(arr[i]);
    }
    free(arr);

    return 0;
}