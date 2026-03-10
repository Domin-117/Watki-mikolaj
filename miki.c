#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define RENIFERY_MAX 9
#define SKRZATY_POZIOM 3
#define SKRZATY_MAX 10

pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_mikolaj = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_renifery = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_skrzaty = PTHREAD_COND_INITIALIZER;

int czekajace_renifery = 0;
int czekajace_skrzaty = 0;
bool mikolaj_zajety_reniferami = false;

void* mikolaj_func(void* arg) {
    while (true) {
        pthread_mutex_lock(&mtx);
        while (czekajace_renifery<RENIFERY_MAX && czekajace_skrzaty < SKRZATY_POZIOM) {
            printf("Mikołaj: Zasypiam\n");
            pthread_cond_wait(&cond_mikolaj, &mtx);
        }
        printf("Mikołaj: Budzę się!\n");
        if (czekajace_renifery==RENIFERY_MAX) {
            printf("Mikołaj: Obsługuję renifery (Dostarczanie prezentów)\n");
            mikolaj_zajety_reniferami = true;
            pthread_cond_broadcast(&cond_renifery);
            pthread_mutex_unlock(&mtx);
            sleep(2);
            pthread_mutex_lock(&mtx);
            czekajace_renifery =0;
            mikolaj_zajety_reniferami = false;
        }
        else if (czekajace_skrzaty >= SKRZATY_POZIOM) {
            printf("Mikołaj: Obsługuję 3 skrzaty (Konsultacje)\n");
            pthread_cond_broadcast(&cond_skrzaty);
            pthread_mutex_unlock(&mtx);
            sleep(1);
            pthread_mutex_lock(&mtx);
            czekajace_skrzaty -= SKRZATY_POZIOM;
        }
        pthread_mutex_unlock(&mtx);
    }
    return NULL;
}

void* renifer_func(void* arg) {
    int id= *(int*)arg;
    while (true) {
        sleep(rand() % 10+5);
        pthread_mutex_lock(&mtx);
        czekajace_renifery++;
        printf("Renifer %d: Przybyłem (%d/%d)\n", id, czekajace_renifery, RENIFERY_MAX);
        if (czekajace_renifery == RENIFERY_MAX) {
            pthread_cond_signal(&cond_mikolaj);
        }
        pthread_cond_wait(&cond_renifery, &mtx);
        printf("Renifer %d: Lecę\n", id);
        pthread_mutex_unlock(&mtx);
    }
}

void* skrzat_func(void* arg) {
    int id = *(int*)arg;
    while (true) {
        sleep(rand() % 5+1);
        pthread_mutex_lock(&mtx);
        if (czekajace_skrzaty < SKRZATY_POZIOM) {
            czekajace_skrzaty++;
            printf("Skrzat %d: Mam problem (%d/%d)\n", id, czekajace_skrzaty, SKRZATY_POZIOM);

            if (czekajace_skrzaty==SKRZATY_POZIOM) {
                pthread_cond_signal(&cond_mikolaj);
            }
            pthread_cond_wait(&cond_skrzaty, &mtx);
            printf("Skrzat %d: Konsultuję\n", id);
        } else {
            pthread_mutex_unlock(&mtx);
            continue;
        }
        pthread_mutex_unlock(&mtx);
    }
}

int main() {
    pthread_t t_mikolaj, t_renifery[RENIFERY_MAX], t_skrzaty[SKRZATY_MAX];
    int r_ids[RENIFERY_MAX], s_ids[SKRZATY_MAX];
    pthread_create(&t_mikolaj, NULL, mikolaj_func, NULL);
    for (int i=0; i < RENIFERY_MAX; i++) {
        r_ids[i] = i+1;
        pthread_create(&t_renifery[i], NULL, renifer_func, &r_ids[i]);
    }
    for (int i =0; i < SKRZATY_MAX; i++) {
        s_ids[i] =i+1;
        pthread_create(&t_skrzaty[i], NULL, skrzat_func, &s_ids[i]);
    }
    pthread_join(t_mikolaj, NULL);
    return 0;
}
