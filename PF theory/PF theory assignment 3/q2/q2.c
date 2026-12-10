#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void fft1D(float *real, float *imag, int N);
void fft2D(float **real_sheet, float **imag_sheet, int N);

int main(){

    FILE *fptr = fopen("grid3d.txt", "r");
    if (fptr == NULL){
        return 0;
    }

    int N;
    fscanf(fptr, "%d", &N);

    float *real = (float *)calloc(N*N*N, sizeof(float)); //continous block of memory as a 3d grid
    float *img = (float *)calloc(N*N*N, sizeof(float));

    float ***realptr = (float ***)calloc(N, sizeof(float **)); // to get to rows u first need to get to sheets themselves
    float ***imgptr = (float ***)calloc(N, sizeof(float **)); 


    for (int i = 0; i<N; i++){
        realptr[i] = (float **)calloc(N, sizeof(float *)); // now u get to rows
        imgptr[i] = (float **)calloc(N, sizeof(float *)); // now u get to rows
        for (int j = 0; j<N; j++){
            realptr[i][j] = (real + (i*N*N) + (j*N)); // now it stores each rows address, (i*N*N) means go to the ith paper box
            // N*N is bascially skipping i papers and then going to jth row in the next paper 
            imgptr[i][j] = (img + (i*N*N) + (j*N)); 
        }
    } // for each sheet, its all rows addressses are in rowptr

    for (int i = 0; i<N; i++){
        for (int j =0; j<N; j++){
            for (int k = 0; k<N; k++){ // 3 loops for 3d
                fscanf(fptr, "%f", &realptr[i][j][k]);
            }
        }
    }

    fclose(fptr);
    for (int i = 0; i<N; i++){ // now apply the function on each sheet
        fft2D(realptr[i], imgptr[i], N);
    }

    float *treal = (float *)calloc(N*N*N, sizeof(float));
    float *timg = (float *)calloc(N*N*N, sizeof(float));

    float ***trealptr = (float ***)calloc(N, sizeof(float **)); 
    float ***timgptr = (float ***)calloc(N, sizeof(float **)); 


    for (int i = 0; i<N; i++){
        trealptr[i] = (float **)calloc(N, sizeof(float *)); 
        timgptr[i] = (float **)calloc(N, sizeof(float *));
        for (int j = 0; j<N; j++){
            trealptr[i][j] = (treal + (i*N*N) + (j*N)); 
            timgptr[i][j] = (timg + (i*N*N) + (j*N)); 
        }
    }

    for (int i =0; i<N; i++){
        for (int j =0; j<N; j++){
            for (int k =0; k<N; k++){
                trealptr[k][j][i] =realptr[i][j][k];
                timgptr[k][j][i] = imgptr[i][j][k];
            }
        }
    }

    for (int i = 0; i<N; i++){ // now apply the function on each sheet transpose
        fft2D(trealptr[i], timgptr[i], N);
    }

    int r;
    int im;
    for (int i = 0; i<N;i++){ // since transposed arr now holds the final values, we will return its output
        // everything we need is also the top layer so first index will be 0
        for (int j= 0; j<N; j++){
            printf("%.2f\n", sqrt(trealptr[0][i][j]*trealptr[0][i][j]+ timgptr[0][i][j]*timgptr[0][i][j]));
        }
    }

    for (int i =0; i<N; i++){
        free(realptr[i]);
        free(trealptr[i]);
        free(imgptr[i]);
        free(timgptr[i]);
    }

    free(img);
    free(real);
    free(treal);
    free(timg);
    free(realptr);
    free(trealptr);
    free(imgptr);
    free(timgptr);

    return 0;
}


void fft1D(float *real, float *imag, int N){ // performs a 1d fft on an array of size N
    float *treal = (float *)calloc(N, sizeof(float));
    float *timg = (float *)calloc(N, sizeof(float));

    for (int i = 0;i<N; i++){
        for (int j = 0; j<N; j++){
            float angle = (-2*3.14159*i*j)/N;
            treal[i] += real[j]*cos(angle)-imag[j]*sin(angle);
            timg[i] += real[j]*sin(angle)+imag[j]*cos(angle);
        }
    }

    for (int i = 0; i<N; i++){// putting answers back in original arrays
        real[i] = treal[i];
        imag[i] = timg[i];
    }
    free(treal);
    free(timg);
}
// Performs a 2D FFT on an N x N sheet using mapped row pointers
void fft2D(float **real_sheet, float **imag_sheet, int N) {
// 1. Apply 1D-FFT along all rows
for (int i = 0; i < N; i++) {
        fft1D(real_sheet[i], imag_sheet[i], N);
    }
    // 2. Apply 1D-FFT along all columns by extracting column data into temporary arrays
    float *tempr = (float *)calloc(N, sizeof(float));
    float *tempi = (float *)calloc(N, sizeof(float));

    for (int i = 0; i<N;i++){ // i picks column
        for (int j = 0; j<N; j++){ // j goes down the rows to copy that column
            tempr[j] = real_sheet[j][i];
            tempi[j] = imag_sheet[j][i];
        }
        fft1D(tempr, tempi, N);
        for (int j = 0; j<N; j++){ // paste it back into the column
            real_sheet[j][i] = tempr[j];
            imag_sheet[j][i] = tempi[j];
        }
    }
    free(tempr);
    free(tempi);
}
