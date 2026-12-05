//Name: DAWOOD ABDUR REHMAN
//SECTION:BS SE 1-C
//Roll#26k-3160

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[100];
    float price;
    int quantity;
};

struct Book *allocateBooks(int n) {
    return (struct Book*)malloc(n*sizeof(struct Book));
}

void inputBooks(struct Book *books, int n) {
    for(int i=0;i<n;i++) {
        printf("\nBook %d\n",i+1);

        printf("ID: ");
        scanf("%d",&books[i].id);

        printf("Title: ");
        getchar();
        fgets(books[i].title,100,stdin);
        books[i].title[strcspn(books[i].title,"\n")] = '\0';

        printf("Price: ");
        scanf("%f",&books[i].price);

        printf("Quantity: ");
        scanf("%d",&books[i].quantity);
    }
}

void displayBooks(struct Book *books, int n) {
    printf("\nID\tTitle\t\t\tPrice\t\tQty\n");

    for(int i=0;i<n;i++) {
        printf("%d\t%-24s%.2f\t\t%d\n",
        books[i].id,books[i].title,books[i].price,books[i].quantity);
    }
}

float calculateTotalValue(struct Book *books, int n) {
    float total = 0;

    for(int i=0;i<n;i++) {
        total += books[i].price*books[i].quantity;
    }

    return total;
}

int findMostExpensive(struct Book *books, int n) {
    int max = 0;

    for(int i=1;i<n;i++) {
        if(books[i].price > books[max].price)
            max = i;
    }

    return max;
}

float calculateMedianPrice(struct Book *books, int n) {
    float *prices = malloc(n*sizeof(float));

    if(prices == NULL)
        return -1;

    for(int i=0;i<n;i++) {
        prices[i] = books[i].price;
    }

    for(int i=0;i<n-1;i++) {
        for(int j=0;j<n-i-1;j++) {
            if(prices[j] > prices[j+1]) {
                float temp = prices[j];
                prices[j] = prices[j+1];
                prices[j+1] = temp;
            }
        }
    }

    float median;

    if(n%2 == 1)
        median = prices[n/2];
    else
        median = (prices[n/2-1]+prices[n/2])/2;

    free(prices);

    return median;
}

float calculateReorderCost(struct Book *books, int n, int *reorderCount) {
    float totalCost = 0;
    *reorderCount = 0;

    printf("\nReorder report (stock below 5, restock to 10 copies):\n");

    for(int i=0;i<n;i++) {
        if(books[i].quantity < 5) {
            int order = 10-books[i].quantity;
            float cost = order*books[i].price*0.80;

            printf("%s - order %d copies - Rs. %.2f\n",
            books[i].title,order,cost);

            totalCost += cost;
            (*reorderCount)++;
        }
    }

    return totalCost;
}

int main() {
    int n;

    do {
        printf("Number of books: ");
        scanf("%d",&n);

        if(n<=0)
            printf("Enter a number greater than zero.\n");

    } while(n<=0);

    struct Book *books = allocateBooks(n);

    if(books == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    inputBooks(books,n);

    displayBooks(books,n);

    printf("\nTotal inventory value: Rs. %.2f\n",
    calculateTotalValue(books,n));

    int index = findMostExpensive(books,n);

    printf("Most expensive book: %s (Rs. %.2f)\n",
    books[index].title,books[index].price);

    float median = calculateMedianPrice(books,n);

    if(median == -1) {
        printf("Memory allocation failed for median calculation.\n");
        free(books);
        return 1;
    }

    printf("\nMedian price: Rs. %.2f\n",median);

    int reorderCount;
    float reorderCost = calculateReorderCost(books,n,&reorderCount);

    if(reorderCount == 0)
        printf("No books need to be reordered.\n");

    printf("Books to reorder: %d\n",reorderCount);
    printf("Total reorder cost: Rs. %.2f\n",reorderCost);

    free(books);

    return 0;
}
