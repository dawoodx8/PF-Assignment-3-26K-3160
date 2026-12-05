//Name: DAWOOD ABDUR REHMAN
//SECTION:BS SE 1-C
//Roll#26k-3160

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if(argc != 2) {
        printf("Error: Provide input filename.\n");
        return 1;
    }

    FILE *fp = fopen(argv[1],"r");

    if(fp == NULL) {
        printf("Error: Cannot open file.\n");
        return 1;
    }

    int n, generations;

    fscanf(fp,"%d",&n);
    fscanf(fp,"%d",&generations);

    int **curr_grid = malloc(n*sizeof(int*));
    int **next_grid = malloc(n*sizeof(int*));

    for(int i=0;i<n;i++) {
        curr_grid[i] = malloc(n*sizeof(int));
        next_grid[i] = malloc(n*sizeof(int));
    }

    for(int i=0;i<n;i++) {
        for(int j=0;j<n;j++) {
            fscanf(fp,"%d",&curr_grid[i][j]);
        }
    }

    fclose(fp);

    for(int g=0;g<generations;g++) {

        for(int i=0;i<n;i++) {
            for(int j=0;j<n;j++) {

                int neighbors = 0;

                for(int x=-1;x<=1;x++) {
                    for(int y=-1;y<=1;y++) {

                        if(x==0 && y==0)
                            continue;

                        int r = i+x;
                        int c = j+y;

                        if(r>=0 && r<n && c>=0 && c<n)
                            neighbors += curr_grid[r][c];
                    }
                }

                if(curr_grid[i][j] == 1) {
                    if(neighbors == 2 || neighbors == 3)
                        next_grid[i][j] = 1;
                    else
                        next_grid[i][j] = 0;
                }
                else {
                    if(neighbors == 3)
                        next_grid[i][j] = 1;
                    else
                        next_grid[i][j] = 0;
                }
            }
        }

        for(int i=0;i<n;i++) {
            for(int j=0;j<n;j++) {
                curr_grid[i][j] = next_grid[i][j];
            }
        }
    }

    printf("Final Grid:\n");

    for(int i=0;i<n;i++) {
        for(int j=0;j<n;j++) {
            printf("%d ",curr_grid[i][j]);
        }
        printf("\n");
    }

    for(int i=0;i<n;i++) {
        free(curr_grid[i]);
        free(next_grid[i]);
    }

    free(curr_grid);
    free(next_grid);

    return 0;
}
