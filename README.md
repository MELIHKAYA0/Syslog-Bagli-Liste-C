# Linux Syslog Okuyucu (Çift Yönlü Bağlı Liste)

Bu proje, Linux işletim sistemlerindeki sistem günlüklerini (`syslog`) C programlama dili ve **Çift Yönlü Bağlı Liste (Doubly Linked List)** veri yapısı kullanarak bellek üzerinde yönetmek amacıyla tasarlanmıştır.

## Proje Amacı

Linux sistemlerde `/var/log/syslog` dosyası, sistemin ve servislerin ürettiği olayları kronolojik olarak saklar. Bu proje, log dosyalarındaki verileri okuyarak her bir log satırını dinamik bir bellek yapısına aktarır. 

Veri yapısı olarak **Çift Yönlü Bağlı Liste** tercih edilmiştir. Bunun temel sebebi:
- Log kayıtları sürekli büyüyen yapılardır, statik diziler (array) yerine dinamik bellek tahsisi (linked list) gerektirir.
- Sistem yöneticileri logları incelerken genellikle **en güncel kayıtlara** (listenin sonuna) ihtiyaç duyar. Çift yönlü bağlı listelerdeki `prev` ve `next` işaretçileri sayesinde, loglar arasında hem baştan sona hem de sondan başa doğru (geriye dönük) çok hızlı ve düşük maliyetli gezinme yapılabilir.

## Kullanılan Teknolojiler
- **Dil:** C
- **Veri Yapısı:** Çift Yönlü Bağlı Liste (Doubly Linked List)
- **Ortam:** Windows (VS Code) / Linux

## Çalıştırma Talimatları

Projeyi kendi bilgisayarınızda derleyip çalıştırmak için aşağıdaki adımları izleyebilirsiniz:

1. Repoyu bilgisayarınıza klonlayın.
2. Terminali açın ve projenin bulunduğu dizine gidin.
3. C dosyasını derlemek için GCC derleyicisini kullanın:
   gcc main.c -o syslog_reader

4. Oluşan çalıştırılabilir dosyayı başlatın:
   ./syslog_reader

*(Not: Projenin çalışabilmesi için main.c ile aynı dizinde bir syslog.txt dosyası bulunmalıdır.)*
