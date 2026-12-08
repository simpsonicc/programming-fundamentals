/* Programmer: Omer Aboya
Program: Pattern printing of a star
date: 27-11-26
difficulty: pretty high
*/

#include <stdio.h>

int main(){
    int N; 
    printf("Enter N: ");
    scanf("%d", &N);

    if ((N % 2) == 0){ // n needs to be a positive odd number 
        printf("Number must be odd\n");
        return 0;
    }
    int left = 0;
    int right = 4*N-3;
    int inner = 1;
   
    int middle = (2*N)-2; // for n as 5 middle is 9
    for (int i =0; i<(3*N)-2; i++){
        for (int j =0; j<(4*N)-3; j++){
            if (i <= N-2){
                if ((j == middle+i) || (j== middle-i)){ // top part
                printf("*");
                }
                else printf(" ");
            }
            else if (i == N-1){ //mid layer
                int newleft = 2*N-2;
                int newright =N;

                for (int k =0; k<(4*N-3); k++){ // mid bottom
                    // if (newleft<0 || newleft>4*N-3){
                    //     break;
                    // }
                    if ((k <= newleft) || (newright >= 4*N-3)){
                        printf("*");
                    }
                    else{
                        printf(" ");
                    }
                    newleft -= 1;
                    newright += 1;
                }
                break;
            }
            else if ((i>N-1) && (i<=2*N-2)){ // middle part below the layer
                left = i-(N-1);
                right = 4*N-4-left; 
                // if (((left<middle-i) && (right>middle+i))){
                if ((j == left) || (j== right)){
                printf("*");
                }
                else printf(" ");
                // }
                // left -= 1;
                // right += 1;
            }

            else if ((i>2*N-2) && (i<=3*N-2)){ // bottom legs
                left = 3*N-3-i; 
                right = 4*N-4-left;
                if (((left>=0) && (right<=4*N-4))){
                    if ((j == left) || (j == right)){
                        printf("*");
                    }
                    else if ((i < 3*N-3) && ((j == middle-inner) || (j == middle+inner))){
                        printf("*");
                    }
                    else printf(" ");
                    // left -= 1;
                    // right += 1;
                }
            }
        }
        if (i > 2*N-2) inner += 2;
        printf("\n");
    }

    return 0;
}