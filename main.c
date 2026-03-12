#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 512 // Bir log satırının alabileceği maksimum karakter sayısı

// Çift Yönlü Bağlı Liste Düğüm (Node) Yapısı
typedef struct Node {
    char logMessage[MAX_LINE_LENGTH]; // Log satırının metnini tutacak dizi
    struct Node* prev;                // Bir önceki log kaydını gösteren işaretçi
    struct Node* next;                // Bir sonraki log kaydını gösteren işaretçi
} Node;

// Yeni bir log satırını çift yönlü bağlı listenin sonuna ekleyen fonksiyon
void logEkle(Node** head, Node** tail, const char* mesaj) {
    // 1. Yeni düğüm için bellekte (heap) yer ayırıyoruz
    Node* yeniDugum = (Node*)malloc(sizeof(Node));
    if (yeniDugum == NULL) {
        printf("Hata: Bellek tahsis edilemedi!\n");
        return;
    }

    // 2. Okunan log mesajını yeni düğümün içine kopyalıyoruz
    strncpy(yeniDugum->logMessage, mesaj, MAX_LINE_LENGTH);
    yeniDugum->logMessage[MAX_LINE_LENGTH - 1] = '\0'; // Güvenlik için string sonlandırma karakteri
    
    // 3. Yeni düğüm her zaman en sona ekleneceği için next işaretçisi NULL olur
    yeniDugum->next = NULL; 

    // 4. Bağlama İşlemleri
    if (*head == NULL) {
        // Eğer liste tamamen boşsa, ilk eleman budur.
        yeniDugum->prev = NULL;
        *head = yeniDugum;
        *tail = yeniDugum;
    } else {
        // Eğer listede eleman varsa, mevcut son elemanın sonuna ekleriz
        yeniDugum->prev = *tail; // Yeni düğümün öncesi, eski son düğüm olur
        (*tail)->next = yeniDugum; // Eski son düğümün sonrası, yeni düğüm olur
        *tail = yeniDugum;         // Kuyruk (tail) işaretçisini yeni düğüme güncelleriz
    }
}

// Listeyi baştan sona okuyup ekrana yazdıran test fonksiyonu
void listeyiYazdir(Node* head) {
    Node* gecici = head;
    printf("\n--- Bellekteki Syslog Kayitlari (Bastan Sona) ---\n");
    while (gecici != NULL) {
        printf("%s", gecici->logMessage);
        gecici = gecici->next; // Bir sonraki düğüme geç
    }
    printf("-------------------------------------------------\n");
}

int main() {
    // Listenin başını (head) ve sonunu (tail) tutacak işaretçiler
    Node* head = NULL;
    Node* tail = NULL;

    printf("Syslog Okuyucu Baslatiliyor...\n");

    // 1. syslog.txt dosyasını okuma (read - "r") modunda açıyoruz
    FILE* dosya = fopen("syslog.txt", "r");
    if (dosya == NULL) {
        printf("Hata: syslog.txt dosyasi bulunamadi veya acilamadi!\n");
        return 1; // Programı hata koduyla sonlandır
    }

    char satirBuffer[MAX_LINE_LENGTH]; // Dosyadan okunan satırı geçici olarak tutacak dizi

    // 2. Dosyayı satır satır okuyup (fgets), bitene kadar (NULL olana kadar) listeye ekliyoruz
    while (fgets(satirBuffer, sizeof(satirBuffer), dosya) != NULL) {
        logEkle(&head, &tail, satirBuffer);
    }

    // İşimiz bitince dosyayı kapatıyoruz
    fclose(dosya);
    printf("Loglar basariyla bagli listeye aktarildi.\n");

    // 3. Kodun çalıştığını görmek için listeyi ekrana yazdırıyoruz
    listeyiYazdir(head);

    return 0;
}