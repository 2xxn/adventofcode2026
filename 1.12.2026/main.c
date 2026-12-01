// straszny kod, patrzenia zakaz
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    char buffer[1024];
    int numbers[2048];
    int i=0, j=0;
    int maximum=0;

    while(true) {
        int sc = read(STDIN_FILENO, &buffer[i], 1);

        if(buffer[i] == '\n' || sc==0) {
            // convert 3ch string to int
            numbers[j] = ((buffer[i-3]-'0')*100)+((buffer[i-2]-'0')*10)+(buffer[i-1]-'0');

            if(numbers[j]>maximum) maximum = numbers[j];
            
            j++;

            // wrap around 
            if(i>1000) i=0;
        }

        if (sc == 0) break; // break once stdin is over
        i++;
    }

    // could do 999 rather than maximum
    int *maxs = calloc(maximum+1, sizeof(int));

    for(i=0; i<j; i++) { 
        maxs[numbers[i]]++;
    }

    int x=0, xi, y=0, yi,z=0, zi;
    int a=100, ai, b=100, bi,c=100, ci;

    // co za SYF
    for(i=0; i<=maximum; i++) {
        if(maxs[i]>x) {
            x=maxs[i];
            xi=i;
        }
        if(maxs[i]<a && maxs[i]>0) {
            a=maxs[i];
            ai=i;
        }
    }
    for(i=0; i<=maximum; i++) {
        if(maxs[i]>y && i != xi) {
            yi=i;
            y=maxs[i];
        }
        if(maxs[i]<b && maxs[i]>0 && i != ai) {
            b=maxs[i];
            bi=i;
        }
    }
    for(i=0; i<=maximum; i++) {
        if(maxs[i]>z && i != xi && i != yi) {
            zi=i;
            z=maxs[i];
        }
        if(maxs[i]<c && maxs[i]>0 && i != ai && i != bi) {
            c=maxs[i];
            ci=i;
        }
    }

    printf("x = %d, y = %d, z = %d\n", xi, yi, zi);
    printf("x*y*z = %d\n", xi*yi*zi);
    printf("a = %d, b = %d, c = %d\n", ai, bi, ci);
    printf("a*b*c = %d", ai*bi*ci);
    
    free(maxs);
    
    return 0;
}