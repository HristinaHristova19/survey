#include <stdio.h>    // Библиотека за вход и изход
#include <string.h>   // Библиотека за работа с текст

#define MAX 10        // Константа за лимита на участниците

int count_entries(void);

int main(void)
{
    // Проверяваме колко души вече са попълнили анкетата
    int current_count = count_entries();

    if (current_count >= MAX)
    {
        printf("Лимитът е достигнат! (10/10)\n");
        return 0;
    }

    char name[50], comment[100];
    int role, rating;

    printf("Участник номер %d от 10\n", current_count + 1);

 
    printf("Въведете име и фамилия: ");
    scanf(" %[^\n]s", name);

    // (do-while)
    // Използваме цикъла, за да не позволим грешни данни за роля.
    do 
    {
        printf("Изберете роля (1-Студент, 2-Преподавател): ");
        scanf("%d", &role);
        if (role != 1 && role != 2)
        {
            printf("Грешка! Моля, въведете 1 или 2.\n");
        }
    } 
    while (role != 1 && role != 2); 

    //ВАЛИДАЦИЯ ЗА ОЦЕНКА
    do 
    {
        printf("Оценка на курса (1-5): ");
        scanf("%d", &rating);
        if (rating < 1 || rating > 5)
        {
            printf("Грешка! Оценката трябва да е между 1 и 5.\n");
        }
    } 
    while (rating < 1 || rating > 5);

    // ЧЕТЕНЕ НА КОМЕНТАР 
    printf("Коментар: ");
    scanf(" %[^\n]s", comment);

    
    FILE *file = fopen("feedback.txt", "a");
    if (file != NULL)
    {
 
        fprintf(file, "Role: %s\n", (role == 1) ? "Student" : "Educator");
        fprintf(file, "Name: %s\n", name);
        fprintf(file, "Rating: %d\n", rating);
        fprintf(file, "Comment: %s\n", comment);
        fprintf(file, "--------------------\n");
        fclose(file); //затваряме файла
        printf("Данните бяха записани успешно!\n");
    }

    return 0;
}

// ФУНКЦИЯ ЗА БРОЕНЕ: Отваря файла само за четене и брои редовете
int count_entries(void)
{
    int count = 0;
    FILE *f = fopen("feedback.txt", "r");
    if (f == NULL) return 0; // Ако файлът не съществува още, значи има 0 записа

    char line[256];
    while (fgets(line, sizeof(line), f))
    {
        // Проверяваме дали редът започва с "Role:", за да броим записа
        if (strncmp(line, "Role:", 5) == 0)
        {
            count++;
        }
    }
    fclose(f);
    return count;
}
