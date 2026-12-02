/*
 * 학생 성적 관리 프로그램
 * - 개발 환경: Visual Studio (C)
 * - 기능: 등록 / 전체 조회 / 검색 / 수정 / 삭제 / 통계 / 성적순 정렬 / 파일 저장·불러오기
 */
#define _CRT_SECURE_NO_WARNINGS   /* Visual Studio에서 scanf, strcpy 등의 경고 방지 */

#include <stdio.h>
#include <string.h>
#include <windows.h>

#define MAX_STUDENTS 100
#define NAME_LEN 20
#define SUBJECTS 3
#define DATA_FILE "students.txt"

 /* 과목 이름 (배열 활용) */
const char* subjectNames[SUBJECTS] = { "국어", "영어", "수학" };

/* 학생 정보 구조체 (선택 심화: 구조체) */
typedef struct {
    int id;                    /* 학번 */
    char name[NAME_LEN];       /* 이름 */
    int scores[SUBJECTS];      /* 과목별 점수 */
    int total;                 /* 총점 */
    double avg;                /* 평균 */
    char grade;                /* 학점 */
} Student;

Student students[MAX_STUDENTS];
int count = 0;                 /* 현재 등록된 학생 수 */

/* ---------- 함수 선언 ---------- */
void clearBuffer(void);
int  readInt(const char* prompt, int min, int max);
void calcResult(Student* s);
int  findById(int id);
void addStudent(void);
void printHeader(void);
void printStudent(const Student* s);
void listStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);
void showStatistics(void);
void sortByAverage(void);
void saveFile(void);
void loadFile(void);
void printMenu(void);

/* ---------- 입력 관련 ---------- */

/* 입력 버퍼 비우기 */
void clearBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* min~max 범위의 정수를 올바르게 입력받을 때까지 반복 (오류 처리) */
int readInt(const char* prompt, int min, int max)
{
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) != 1) {
            printf("  ※ 숫자를 입력해 주세요.\n");
            clearBuffer();
            continue;
        }
        clearBuffer();
        if (value < min || value > max) {
            printf("  ※ %d ~ %d 사이의 값을 입력해 주세요.\n", min, max);
            continue;
        }
        return value;
    }
}

/* ---------- 계산 ---------- */

/* 총점, 평균, 학점 계산 */
void calcResult(Student* s)
{
    int i;
    s->total = 0;
    for (i = 0; i < SUBJECTS; i++) {
        s->total += s->scores[i];
    }
    s->avg = (double)s->total / SUBJECTS;

    if (s->avg >= 90)      s->grade = 'A';
    else if (s->avg >= 80) s->grade = 'B';
    else if (s->avg >= 70) s->grade = 'C';
    else if (s->avg >= 60) s->grade = 'D';
    else                   s->grade = 'F';
}

/* 학번으로 학생 찾기: 있으면 인덱스, 없으면 -1 */
int findById(int id)
{
    int i;
    for (i = 0; i < count; i++) {
        if (students[i].id == id) return i;
    }
    return -1;
}

/* ---------- 출력 ---------- */

void printHeader(void)
{
    printf("\n%-8s %-12s %6s %6s %6s %6s %7s %4s\n",
        "학번", "이름", subjectNames[0], subjectNames[1], subjectNames[2],
        "총점", "평균", "학점");
    printf("---------------------------------------------------------------\n");
}

void printStudent(const Student* s)
{
    printf("%-8d %-12s %6d %6d %6d %6d %7.2f %4c\n",
        s->id, s->name, s->scores[0], s->scores[1], s->scores[2],
        s->total, s->avg, s->grade);
}

/* ---------- 주요 기능 ---------- */

/* 1. 학생 등록 */
void addStudent(void)
{
    Student s;
    int i;
    char prompt[50];

    if (count >= MAX_STUDENTS) {
        printf("  ※ 더 이상 등록할 수 없습니다. (최대 %d명)\n", MAX_STUDENTS);
        return;
    }

    s.id = readInt("학번 (1~999999999): ", 1, 999999999);
    if (findById(s.id) != -1) {
        printf("  ※ 이미 등록된 학번입니다.\n");
        return;
    }

    printf("이름: ");
    scanf("%19s", s.name);
    clearBuffer();

    for (i = 0; i < SUBJECTS; i++) {
        sprintf(prompt, "%s 점수 (0~100): ", subjectNames[i]);
        s.scores[i] = readInt(prompt, 0, 100);
    }

    calcResult(&s);
    students[count++] = s;
    printf("  ▶ %s 학생이 등록되었습니다.\n", s.name);
}

/* 2. 전체 조회 */
void listStudents(void)
{
    int i;
    if (count == 0) {
        printf("  ※ 등록된 학생이 없습니다.\n");
        return;
    }
    printHeader();
    for (i = 0; i < count; i++) {
        printStudent(&students[i]);
    }
    printf("\n총 %d명\n", count);
}

/* 3. 검색 (학번 / 이름) */
void searchStudent(void)
{
    int mode, i, found = 0;
    char name[NAME_LEN];

    printf("  1) 학번으로 검색   2) 이름으로 검색\n");
    mode = readInt("선택: ", 1, 2);

    if (mode == 1) {
        int id = readInt("학번: ", 1, 999999999);
        int idx = findById(id);
        if (idx == -1) {
            printf("  ※ 해당 학번의 학생이 없습니다.\n");
        }
        else {
            printHeader();
            printStudent(&students[idx]);
        }
    }
    else {
        printf("이름: ");
        scanf("%19s", name);
        clearBuffer();
        for (i = 0; i < count; i++) {
            if (strcmp(students[i].name, name) == 0) {
                if (!found) printHeader();
                printStudent(&students[i]);
                found = 1;
            }
        }
        if (!found) printf("  ※ 해당 이름의 학생이 없습니다.\n");
    }
}

/* 4. 성적 수정 */
void updateStudent(void)
{
    int id, idx, i;
    char prompt[50];

    id = readInt("수정할 학생의 학번: ", 1, 999999999);
    idx = findById(id);
    if (idx == -1) {
        printf("  ※ 해당 학번의 학생이 없습니다.\n");
        return;
    }

    printf("  현재 정보:");
    printHeader();
    printStudent(&students[idx]);

    for (i = 0; i < SUBJECTS; i++) {
        sprintf(prompt, "새 %s 점수 (0~100): ", subjectNames[i]);
        students[idx].scores[i] = readInt(prompt, 0, 100);
    }
    calcResult(&students[idx]);
    printf("  ▶ 수정되었습니다.\n");
}

/* 5. 학생 삭제 */
void deleteStudent(void)
{
    int id, idx, i;

    id = readInt("삭제할 학생의 학번: ", 1, 999999999);
    idx = findById(id);
    if (idx == -1) {
        printf("  ※ 해당 학번의 학생이 없습니다.\n");
        return;
    }

    for (i = idx; i < count - 1; i++) {   /* 뒤 요소를 앞으로 당김 */
        students[i] = students[i + 1];
    }
    count--;
    printf("  ▶ 삭제되었습니다.\n");
}

/* 6. 통계 (과목별 평균, 전체 평균, 최고/최저 점수자) */
void showStatistics(void)
{
    int i, j, maxIdx = 0, minIdx = 0;
    double subjectSum[SUBJECTS] = { 0 };
    double totalAvg = 0;

    if (count == 0) {
        printf("  ※ 등록된 학생이 없습니다.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        for (j = 0; j < SUBJECTS; j++) {
            subjectSum[j] += students[i].scores[j];
        }
        totalAvg += students[i].avg;
        if (students[i].total > students[maxIdx].total) maxIdx = i;
        if (students[i].total < students[minIdx].total) minIdx = i;
    }

    printf("\n===== 성적 통계 (%d명) =====\n", count);
    for (j = 0; j < SUBJECTS; j++) {
        printf("%s 평균: %.2f\n", subjectNames[j], subjectSum[j] / count);
    }
    printf("전체 평균: %.2f\n", totalAvg / count);
    printf("최고 총점: %s (%d점)\n", students[maxIdx].name, students[maxIdx].total);
    printf("최저 총점: %s (%d점)\n", students[minIdx].name, students[minIdx].total);
}

/* 7. 평균 높은 순으로 정렬 후 출력 (버블 정렬) */
void sortByAverage(void)
{
    int i, j;
    Student temp;

    if (count == 0) {
        printf("  ※ 등록된 학생이 없습니다.\n");
        return;
    }

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (students[j].avg < students[j + 1].avg) {
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    printf("  ▶ 평균 높은 순으로 정렬했습니다.");
    printHeader();
    for (i = 0; i < count; i++) {
        printf("%-3d", i + 1);   /* 석차 */
        printStudent(&students[i]);
    }
}

/* 8. 파일 저장 (선택 심화: 파일 입출력) */
void saveFile(void)
{
    FILE* fp = fopen(DATA_FILE, "w");
    int i;
    if (fp == NULL) {
        printf("  ※ 파일을 열 수 없습니다.\n");
        return;
    }
    fprintf(fp, "%d\n", count);
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d %s %d %d %d\n", students[i].id, students[i].name,
            students[i].scores[0], students[i].scores[1], students[i].scores[2]);
    }
    fclose(fp);
    printf("  ▶ %d명의 데이터를 %s 에 저장했습니다.\n", count, DATA_FILE);
}

/* 9. 파일 불러오기 */
void loadFile(void)
{
    FILE* fp = fopen(DATA_FILE, "r");
    int n, i;
    if (fp == NULL) {
        printf("  ※ 저장된 파일이 없습니다. (%s)\n", DATA_FILE);
        return;
    }
    if (fscanf(fp, "%d", &n) != 1 || n < 0 || n > MAX_STUDENTS) {
        printf("  ※ 파일 형식이 올바르지 않습니다.\n");
        fclose(fp);
        return;
    }
    count = 0;
    for (i = 0; i < n; i++) {
        Student s;
        if (fscanf(fp, "%d %19s %d %d %d", &s.id, s.name,
            &s.scores[0], &s.scores[1], &s.scores[2]) != 5) break;
        calcResult(&s);
        students[count++] = s;
    }
    fclose(fp);
    printf("  ▶ %d명의 데이터를 불러왔습니다.\n", count);
}

/* ---------- 메뉴 / main ---------- */

void printMenu(void)
{
    printf("\n========== 학생 성적 관리 ==========\n");
    printf(" 1. 학생 등록\n");
    printf(" 2. 전체 조회\n");
    printf(" 3. 학생 검색\n");
    printf(" 4. 성적 수정\n");
    printf(" 5. 학생 삭제\n");
    printf(" 6. 성적 통계\n");
    printf(" 7. 평균순 정렬\n");
    printf(" 8. 파일 저장\n");
    printf(" 9. 파일 불러오기\n");
    printf(" 0. 종료\n");
    printf("====================================\n");
}

int main(void)
{
    int menu;
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    do {
        printMenu();
        menu = readInt("메뉴 선택: ", 0, 9);

        switch (menu) {
        case 1: addStudent();    break;
        case 2: listStudents();  break;
        case 3: searchStudent(); break;
        case 4: updateStudent(); break;
        case 5: deleteStudent(); break;
        case 6: showStatistics(); break;
        case 7: sortByAverage(); break;
        case 8: saveFile();      break;
        case 9: loadFile();      break;
        case 0: printf("프로그램을 종료합니다.\n"); break;
        }
    } while (menu != 0);

    return 0;
}