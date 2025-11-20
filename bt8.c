#include <stdio.h>
#include <string.h>

struct Product {
    int id;
    char name[50];
    float price_in;
    float price_out;
    int quantity;
};

struct Product products[100];
int n = 0;
float revenue = 0.0;

int findById(int id){
    int i;
    for(i=0;i<n;i++) if(products[i].id==id) return i;
    return -1;
}

int findByName(char key[]){
    int i;
    for(i=0;i<n;i++) if(strcmp(products[i].name,key)==0) return i;
    return -1;
}

void sortAsc(){
    int i,j;
    for(i=0;i<n-1;i++){
        for(j=0;j<n-i-1;j++){
            if(products[j].price_out > products[j+1].price_out){
                struct Product temp = products[j];
                products[j] = products[j+1];
                products[j+1] = temp;
            }
        }
    }
}

void sortDesc(){
    int i,j;
    for(i=0;i<n-1;i++){
        for(j=0;j<n-i-1;j++){
            if(products[j].price_out < products[j+1].price_out){
                struct Product temp = products[j];
                products[j] = products[j+1];
                products[j+1] = temp;
            }
        }
    }
}

void displayProducts(){
    int i;
    printf("Danh sach san pham:\n");
    for(i=0;i<n;i++){
        printf("ID:%d Ten:%s Gia nhap:%.2f Gia ban:%.2f So luong:%d\n",
               products[i].id,products[i].name,products[i].price_in,products[i].price_out,products[i].quantity);
    }
}

int main(){
    int choice,i,pos,qty;
    char key[50];
    do{
        printf("\n===== MENU =====\n");
        printf("1. Nhap so luong va thong tin san pham\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham\n");
        printf("4. Cap nhat thong tin san pham\n");
        printf("5. Sap xep san pham theo gia\n");
        printf("6. Tim kiem san pham\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf("9. Thoat\n");
        printf("Lua chon: "); scanf("%d",&choice); getchar();

        switch(choice){
            case 1:
                printf("Nhap so luong san pham: "); scanf("%d",&n); getchar();
                for(i=0;i<n;i++){
                    products[i].id=i+1;
                    printf("San pham %d:\n",i+1);
                    printf("Ten: "); fgets(products[i].name,50,stdin); products[i].name[strcspn(products[i].name,"\n")]=0;
                    printf("Gia nhap: "); scanf("%f",&products[i].price_in); getchar();
                    printf("Gia ban: "); scanf("%f",&products[i].price_out); getchar();
                    printf("So luong: "); scanf("%d",&products[i].quantity); getchar();
                    revenue -= products[i].price_in * products[i].quantity;
                }
                break;
            case 2:
                displayProducts();
                break;
            case 3:
                printf("Nhap ten san pham: "); fgets(key,50,stdin); key[strcspn(key,"\n")]=0;
                pos = findByName(key);
                if(pos!=-1){
                    printf("San pham da ton tai. Nhap so luong: "); scanf("%d",&qty); getchar();
                    products[pos].quantity += qty;
                    revenue -= products[pos].price_in * qty;
                } else {
                    pos = n;
                    products[pos].id = n+1;
                    strcpy(products[pos].name,key);
                    printf("Gia nhap: "); scanf("%f",&products[pos].price_in); getchar();
                    printf("Gia ban: "); scanf("%f",&products[pos].price_out); getchar();
                    printf("So luong: "); scanf("%d",&products[pos].quantity); getchar();
                    revenue -= products[pos].price_in * products[pos].quantity;
                    n++;
                }
                break;
            case 4:
                printf("Nhap ID san pham can cap nhat: "); scanf("%d",&pos); getchar();
                pos = findById(pos);
                if(pos==-1) printf("Khong tim thay.\n");
                else{
                    printf("Ten moi: "); fgets(products[pos].name,50,stdin); products[pos].name[strcspn(products[pos].name,"\n")]=0;
                    printf("Gia nhap moi: "); scanf("%f",&products[pos].price_in); getchar();
                    printf("Gia ban moi: "); scanf("%f",&products[pos].price_out); getchar();
                    printf("So luong moi: "); scanf("%d",&products[pos].quantity); getchar();
                }
                break;
            case 5:
                printf("1. Tang dan 2. Giam dan: "); scanf("%d",&pos); getchar();
                if(pos==1) sortAsc();
                else if(pos==2) sortDesc();
                break;
            case 6:
                printf("Nhap ten san pham can tim: "); fgets(key,50,stdin); key[strcspn(key,"\n")]=0;
                pos = findByName(key);
                if(pos==-1) printf("Khong tim thay.\n");
                else
                    printf("ID:%d Ten:%s Gia nhap:%.2f Gia ban:%.2f So luong:%d\n",
                           products[pos].id,products[pos].name,products[pos].price_in,products[pos].price_out,products[pos].quantity);
                break;
            case 7:
                printf("Nhap ID san pham can ban: "); scanf("%d",&pos); getchar();
                pos = findById(pos);
                if(pos==-1) printf("Khong tim thay.\n");
                else if(products[pos].quantity==0) printf("Het hang.\n");
                else{
                    printf("Nhap so luong can ban: "); scanf("%d",&qty); getchar();
                    if(qty>products[pos].quantity) printf("Khong con du hang.\n");
                    else{
                        products[pos].quantity -= qty;
                        revenue += qty * products[pos].price_out;
                    }
                }
                break;
            case 8:
                printf("Doanh thu hien tai: %.2f\n",revenue);
                break;
            case 9: printf("Thoat.\n"); break;
            default: printf("Lua chon khong hop le.\n");
        }

    }while(choice!=9);

    return 0;
}
