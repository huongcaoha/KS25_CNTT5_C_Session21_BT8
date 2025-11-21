#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct  {
	int id ;
	char name[50];
	float importPrice ;
	float exportPrice ;
	int stock ;
}Product;

void displayMenu(Product *products, int length){
	if(length <= 0 ){
		printf("Danh sach san pham trong \n");
		return ;
	}
	printf("______________Danh Sach San Pham________________\n");
	for(int i = 0 ; i < length ; i++){
		printf("ID : %d | Name : %s | Import : %.2f | Export : %.2f | Stock : %d \n",
			products[i].id , products[i].name,products[i].importPrice,
				products[i].exportPrice,products[i].stock);
	}
	printf("\n");
}

void enterInfoProduct(Product *products,int *length , int *currentId){
	int n ; 
	printf("Nhap so luong san pham muon them : ");
	scanf("%d",&n);
	getchar();
	
	for(int i = 0 ; i < n ; i++){
		Product product ;
		product.id = *currentId ;
		(*currentId)++;
		
		printf("Nhap thong tin san pham : %d \n",i+1);
		printf("Nhap ten san pham : ");
		fgets(product.name,sizeof(product.name),stdin);
		product.name[strcspn(product.name,"\n")] = 0 ;
		
		printf("NHap gia goc cua san pham : ");
		scanf("%f",&product.importPrice);
		
		printf("Nhap gia ban cua san pham : ");
		scanf("%f",&product.exportPrice);
		while(getchar() != '\n');
		product.stock = 0 ;
		
		products[*length+i] = product;
	}
	*length += n ;
	printf("Nhap san pham thanh cong \n");
}

void addProduct(Product *products , int length ,float *revenue){
	int id , quantity ;
	printf("NHap id san pham muon them so luong : ");
	scanf("%d",&id);
	
	for(int i = 0 ; i < length ; i++){
		if(products[i].id == id){
			printf("Nhap so luong muon mua : ");
			scanf("%d",&quantity);
			float totalMoney = products[i].importPrice * quantity ;
			if(*revenue - totalMoney < 0){
				printf("Khong du tien \n");
				return ;
			}else {
				products[i].stock += quantity ;
				*revenue -= totalMoney ;
				printf("Nhap hang thanh cong \n");
				return ;
			}
		}
	}
	printf("Khong tim thay san pham co id = %d \n",id);
}

void updateProduct(Product *products ,int length){
	int id ;
	printf("Nhap vao id muon sua : ");
	scanf("%d",&id);
	getchar();
	
	for(int i = 0 ; i < length ; i++){
		if(products[i].id == id){
			Product product ;
			product.id = products[i].id ;
		
			printf("Nhap ten san pham : ");
			fgets(product.name,sizeof(product.name),stdin);
			product.name[strcspn(product.name,"\n")] = 0 ;
		
			printf("NHap gia goc cua san pham : ");
			scanf("%f",&product.importPrice);
		
			printf("Nhap gia ban cua san pham : ");
			scanf("%f",&product.exportPrice);
		
			product.stock = products[i].stock ;
			
			products[i] = product ;
			printf("Cap nhat thanh cong \n");
			return ;
		}
	}
	printf("khong tim thay san pham co id = %d \n");
}

void sortPrice(Product *products , int length){
	printf("1. Sap xep gia ban tang dan \n");
	printf("2. Sap xep gia ban giam dan \n");
	int choose ;
	printf("Lua chon cua ban la gi ? : ");
	scanf("%d",&choose);
	
	if(choose == 1){
		for(int i = 0 ;i < length -1 ; i++){
			for(int j = 0 ; j < length - i - 1 ; j++ ){
				if(products[j].exportPrice > products[j+1].exportPrice){
					Product tmp = products[j];
					products[j] = products[j+1];
					products[j+1] = tmp ;
				}
			}
		}
		printf("Sap xep tang dan thanh cong \n");
	}else if (choose == 2){
		for(int i = 0 ;i < length -1 ; i++){
			for(int j = 0 ; j < length - i - 1 ; j++ ){
				if(products[j].exportPrice < products[j+1].exportPrice){
					Product tmp = products[j];
					products[j] = products[j+1];
					products[j+1] = tmp ;
				}
			}
		}
		printf("Sap xep giam dan thanh cong \n");
	}else {
		printf("Lua chon khong dung \n");
	}
}

void searchProduct(Product *products,int length){
	while(getchar() != '\n');
	char name[50];
	printf("Nhap ten san pham muon tim : ");
	fgets(name,sizeof(name),stdin);
	name[strcspn(name,"\n")] = 0 ;
	
	
	for(int i = 0 ; i < length ; i++){
		if(strcmp(products[i].name, name) == 0){
			printf("Tim thay san pham : \n");
			printf("ID : %d | Name : %s | Import : %.2f | Export : %.2f | Stock : %d \n",
			products[i].id , products[i].name,products[i].importPrice,
				products[i].exportPrice,products[i].stock);
				return ;
		}
	}
	printf("Khong tim thay san pham : %s \n",name);
}

void sellProduct(Product *products, int length ,float *revenue){
	int id , quantity ;
	printf("Nhap ma san pham muon ban : ");
	scanf("%d",&id);
	
	for(int i = 0 ; i < length ; i++){
		if(products[i].id == id){
			printf("Nhap so luong san pham muon ban : ");
			scanf("%d",&quantity);
			
			if(products[i].stock < quantity){
				printf("Khong du san pham \n");
				return ;
			}else {
				products[i].stock -= quantity ;
				*revenue += (products[i].exportPrice * quantity);
				if(products[i].stock == 0){
					printf("Sau khi ban xong thì san pham nay het hang \n");
				}
				return ;
			}
		}
	}
	printf("Khong tim thay san pham co id = %d \n",id);
}
int main (){
	float revenue = 1000000 ;
	Product products[100];
	int length = 0 ;
	int currentId = 1 ;
	int choice = 0 ;
	
	do {
		printf("_________________MENU_______________\n");
		printf("1. NHap thong tin san pham \n");
		printf("2. Hien thi danh sach san pham \n");
		printf("3. Nhap hang vao kho \n");
		printf("4. Cap nhat thong tin san pham \n");
		printf("5. Sap xep san pham theo gia ban (tang dan | giam dan )\n");
		printf("6. Tim kiem san pham \n");
		printf("7. Ban san pham \n");
		printf("8. In ra doanh thu \n");
		printf("9. Thoat chuong trình \n");
		
		printf("Nhap lua chon cua ban : ");
		scanf("%d",&choice);
		
		switch(choice){
			case 1 : {
				enterInfoProduct(products,&length,&currentId);
				break;
			}
			case 2 : {
				displayMenu(products,length);
				break;
			}
			case 3 : {
				addProduct(products,length,&revenue);
				break;
			}
			case 4 : {
				updateProduct(products,length);
				break;
			}
			case 5 : {
				sortPrice(products,length);
				break;
			}
			case 6 : {
				searchProduct(products,length);
				break;
			}
			case 7 : {
				sellProduct(products,length ,&revenue);
				break;
			}
			case 8 : {
				printf("Doanh thu hien tai : %.2f \n",revenue);
				break;
			}
			case 9 : {
				printf("Tam biet !!!");
				break;
			}
			default : {
				printf("Lua chon khong dung !!!\n");
				break;
			}
		}
	}while(choice != 9 );
	
	
}
