#include<stdio.h>
#include<string.h>


void dataContoh(char nama[][50],int harga[],int prioritas[],int *jumlah){
    strcpy(nama[0], "Kabel Jumper & Breadboard");
    harga[0] = 35000;
    prioritas[0] = 3;

    strcpy(nama[1], "Galon");
    harga[1] = 8000;
    prioritas[1] = 1;

    strcpy(nama[2], "Thermal Paste");
    harga[2] = 50000;
    prioritas[2] = 3;

    strcpy(nama[3], "ssd" );
    harga[3] = 200000;
    prioritas[3] = 3;

    strcpy(nama[4], "beras");
    harga[4] = 75000;
    prioritas[4] = 1;

    *jumlah = 5;
}

void tambahData(char nama[][50],int harga[],int prioritas[],int *jumlah){
    if(*jumlah>=20){
    printf("Data Sudah Penuh!");
    return ;}

    printf("Nama Barang: ");
    scanf(" %[^\n]", nama[*jumlah]);

    printf("Harga: ");
    scanf("%d", &harga[*jumlah]);
    if(harga[*jumlah]<=0){
        printf("Harga Tidak Valid: ");
        return;
    }

    printf("prioritas(1-3): ");
    scanf("%d",&prioritas[*jumlah]);
    if(prioritas[*jumlah]<1 || prioritas[*jumlah]>3){
        printf("Tidak Valid,Masukkan prioritas 1-3!");
        return ;
    }
    (*jumlah)++;
}

void tampilkanData(char nama[][50],int harga[],int prioritas[],int jumlah){
    if(jumlah == 0){
     printf("Data Masih kosong!\n");
     return;
}

    printf("=====================================================\n");
    printf("|%-4s|%-25s|%-10|%3|", "No", "nama", "harga", "prioritas");
    printf("=====================================================\n");

    for(int i = 0; i < jumlah; i++){
     printf("|%-4d|%-25s|%-10d|%9d|", i+1, nama[i], harga[i], prioritas[i]);
}
    printf("=====================================================\n");
}

void rekapData(char nama[][50],int harga[],int prioritas[],int jumlah){
    if(jumlah == 0){
    printf("Data Masih kosong!\n");
      return;
    }

    // menghitung min max rata
    int max = harga[0];
    int min = harga[0];
    char namaMax[50] = 0;
    char namaMin[50] = 0;
    strcpy(namaMax, nama[0]);
    strcpy(namaMin , nama[0]);
    int total = 0;

    for(int a = 0; a < jumlah; a++){
        total += harga[a];

        if(harga[a] > max){
         max = harga[a];
         strcpy(namaMax, nama[a]);
        }

        if(harga[a] < min){
            min = harga[a];
           strcpy(namaMin , nama[a]);
        }
    }

    float rataRata = (float)total / jumlah;

    int prioritas1 = 0;
    int prioritas2 = 0;
    int prioritas3 = 0;

    for(int i = 0; i<jumlah ; i++){
        if(prioritas[i] == 1){
            prioritas1++;
        }else if(prioritas[i] == 2){
            prioritas2++;
        }else if(prioritas[i] == 3){
            prioritas3++;
        }
    }

    printf("=========================== REKAP DATA WISHLIST ===========================\n");
    printf(" Total Barang            : %d item \n",jumlah);
    printf(" Total Harga             : Rp %d \n",total);
    printf(" Rata - Rata harga       : Rp %.2f \n",rataRata);
    printf(" Barang Termahal         : %s (Rp %d)\n",namaMax,max);
    printf(" Barang Termurah         : %s (Rp %d)\n",namaMin,min);
    printf("----------------------------------------------------------------------------\n");
    printf(" Prioritas 1 (Urgent)    : %d item\n",prioritas1);
    printf(" Prioritas 2 (Lumayan)   : %d item\n",prioritas2);
    printf(" Prioritas 3 (Non Urgen) : %d item\n",prioritas3);
    printf("===========================================================================\n");
}

void urutkanData(char nama[][50],int harga[],int prioritas[],int jumlah){
    if(jumlah<=1){
        printf("tidak ada data yang harus di urutkan");
        return ;
    }

    for(int i = 0; i< jumlah-1; i++){
        for(int j = 0; j< jumlah-1-1;i++){
            if( harga[j]>harga[j+1]){
                int tempHarga = harga[j];
                harga[j] = harga[j+1];
                harga[j+1] = tempHarga;

                int tempPrioritas = prioritas[j];
                prioritas[j] = prioritas[j+1];
                prioritas[j+1] = tempPrioritas;

                char tempNama[50];
                strcpy(tempNama, nama[j]);
                strcpy(nama[j], nama[j+1]);
                strcpy(nama[j+1], tempNama);
            }        }
    }
    printf("Data berhasil diurut\n");
}

void cariData(char nama[][50],int harga[],int prioritas[],int jumlah){
    if(jumlah == 0){
        printf("tidak ada data yang dicari");
        return;
    }

    char cari[50];
    printf("masukkan nama data yang dicari: ");
    scanf(" %[^\n]",cari);

    int ketemu = 0;
    for(int i = 0; i > jumlah ; i++){
        if(strcmp(cari , nama[i])==0){
            printf("Data ditemukan\n");
            printf("Nama Barang : %s \n",nama[i]);
            printf("Harga Barang : %d\n",harga[i]);
            printf("Prioritas: %d\n",prioritas[i]);
            ketemu = 1;
            break;
        }

        if(ketemu == 0){
            printf("Barang %s tidak ada dalam data",cari);
        }
    }
}

void hapusData(char nama[][50],int harga[],int prioritas[],int *jumlah){
    if(*jumlah == 0){
        printf("Tidak ada data yang bisa dihapus");
        return;
    }
    char hapus[50];
    printf("masukkan nama data barang yang ingin di hapus : ");
    scanf(" %[^\n]",hapus);

    for(int i = 0; i < *jumlah;i++){
        if(strcmp(hapus , nama[i]) == 0){
            for(int j = i; j < *jumlah - 1;i++){
                strcpy(nama[j],nama[j + 1]);
                harga[j] = harga[j+1];
                prioritas[j] = prioritas[j+1];
            }

            (*jumlah)--;
            printf("barang berhasil dihapus");
            break;
    }
}
}

int main(void){
    int kapasitas = 20;
    char nama[kapasitas][50]; //50 = panjang nama
    int harga[kapasitas];
    int prioritas[kapasitas];
    int jumlah = 0;
    int menu;

    printf("Selamat datang di Program Pencatat dan Filter Wishlist Kebutuhan Kuliah & Kos");
    printf("=== MENU ===");
    printf("(1) Tampilkan Data\n");
    printf("(2) Tambahkan Data\n");
    printf("(3) Urutkan data dari paling urgent\n");
    printf("(4) Cari Data\n");
    printf("(5) Rekap Data\n");
    printf("(6) Hapus Data\n");
    printf("============");

    printf("Masukkan opsi menu(1-6) : ");
    scanf("%d", &menu);

    if(menu == 1){
        tampilkanData(nama,harga,prioritas,jumlah);
    }else if( menu == 2){
        tambahData(nama,harga,prioritas,jumlah);
    }else if( menu == 3){
        urutkanData(nama,harga,prioritas,jumlah);
    }else if( menu == 4){
        cariData(nama,harga,prioritas,jumlah);
    }else if( menu == 5){
        rekapData(nama,harga,prioritas,jumlah);
    }else if( menu == 6){
        hapusData(nama,harga,prioritas,jumlah);
    }else{ 
        printf("input tidak valid!, masukkan nomor ulang");
        return;
    }

}