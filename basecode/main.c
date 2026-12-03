//
//  main.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include <time.h>
#include <string.h>
#include "smm_object.h"
#include "smm_database.h"
#include "smm_common.h"

#define BOARDFILEPATH "marbleBoardConfig.txt"
#define FOODFILEPATH "marbleFoodConfig.txt"
#define FESTFILEPATH "marbleFestivalConfig.txt"


//board configuration parameters
static int board_nr;
static int food_nr;
static int festival_nr;
static int player_nr;

//player
typedef struct {
    char name[MAX_CHARNAME];    //이름
    int position;               //현재 위치 (보드 칸 번호)
    int energy;                 //현재 에너지
    int credit;                 //누적 학점
    int flag_graduate;          //졸업 여부
    int flag_experiment;        //실험중 여부
    int exp_threshold;          //실험 성공 기준값
} smm_player_t;

static smm_player_t* smm_players = NULL;   //플레이어 수 입력 후 동적 할당


//function prototypes
int isGraduated(void); //check if any player is graduated
int generatePlayers(int n, int initEnergy); //generate a new player
void goForward(int player, int step); //make player go "step" steps on the board (check if player is graduated)
void printPlayerStatus(void); //print all player status at the beginning of each turn
float calcAverageGrade(int player); //calculate average grade of the player
smmGrade_e takeLecture(int player, char *lectureName, int credit); //take the lecture (insert a grade of the player)
void* findGrade(int player, char *lectureName); //find the grade from the player's grade history
void printGrades(int player); //print all the grade history of the player
int rolldie(int player);
void actionNode(int player);
void doExperiment(int player);
int findNodeByType(int type);


//입력 버퍼에서 현재 줄의 나머지를 버림 (fflush(stdin) 대신 사용)
static void clearInputLine(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

//한 줄을 입력받아 첫 글자를 반환
static int getUserChar(void)
{
    int c = getchar();

    if (c == EOF)   //입력이 끝나면(Ctrl+Z 등) 무한 반복을 막기 위해 프로그램 종료
    {
        printf("\n[INFO] input stream is closed. Exit the game.\n");
        exit(0);
    }
    if (c != '\n')
        clearInputLine();
    return c;
}


//졸업한 플레이어 번호를 반환 (없으면 -1)
int isGraduated(void)
{
    int i;
    for (i = 0; i < player_nr; i++)
    {
        if (smm_players[i].flag_graduate == 1)
            return i;
    }
    return -1;
}


//특정 유형의 첫번째 노드 번호를 반환 (없으면 -1)
int findNodeByType(int type)
{
    int i;
    for (i = 0; i < board_nr; i++)
    {
        if (smmObj_getObjectType(smmdb_getData(LISTNO_NODE, i)) == type)
            return i;
    }
    return -1;
}


int generatePlayers(int n, int initEnergy)
{
    int i;

    smm_players = (smm_player_t*)malloc(n * sizeof(smm_player_t));
    if (smm_players == NULL)
    {
        printf("[ERROR] failed to allocate memory for players\n");
        return -1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Input %i-th player name: ", i + 1);
        if (scanf("%199s", smm_players[i].name) != 1)
        {
            printf("\n[INFO] input stream is closed. Exit the game.\n");
            return -1;
        }
        clearInputLine();

        smm_players[i].position = 0;
        smm_players[i].energy = initEnergy;
        smm_players[i].credit = 0;
        smm_players[i].flag_graduate = 0;
        smm_players[i].flag_experiment = 0;
        smm_players[i].exp_threshold = 0;
    }

    return 0;
}


void printPlayerStatus(void)
{
    int i;

    printf("\n================================ PLAYER STATUS ================================\n");
    for (i = 0; i < player_nr; i++)
    {
        void* nodePtr = smmdb_getData(LISTNO_NODE, smm_players[i].position);

        printf(" %s : position %i (%s), credit %i, energy %i, %s\n",
               smm_players[i].name,
               smm_players[i].position,
               smmObj_getObjectName(nodePtr),
               smm_players[i].credit,
               smm_players[i].energy,
               smm_players[i].flag_experiment ? "in experiment" : "not in experiment");
    }
    printf("===============================================================================\n");
}


//수강 이력에서 강의를 찾음 (없으면 NULL)
void* findGrade(int player, char *lectureName)
{
    int i;
    int listNo = LISTNO_OFFSET_GRADE + player;
    int len = smmdb_len(listNo);

    for (i = 0; i < len; i++)
    {
        void* gradePtr = smmdb_getData(listNo, i);
        if (strcmp(smmObj_getObjectName(gradePtr), lectureName) == 0)
            return gradePtr;
    }
    return NULL;
}


//강의를 수강하고 랜덤 성적을 수강 이력에 추가
smmGrade_e takeLecture(int player, char *lectureName, int credit)
{
    smmGrade_e grade = (smmGrade_e)(rand() % MAX_GRADE);
    void* gradePtr = smmObj_genObject(lectureName, SMMNODE_OBJTYPE_GRADE, SMMNODE_TYPE_LECTURE, credit, 0, grade);

    if (gradePtr == NULL)
    {
        printf("[ERROR] failed to generate a grade object\n");
        return grade;
    }
    smmdb_addTail(LISTNO_OFFSET_GRADE + player, gradePtr);

    return grade;
}


//학점 가중 평균 평점
float calcAverageGrade(int player)
{
    int i;
    int listNo = LISTNO_OFFSET_GRADE + player;
    int len = smmdb_len(listNo);
    int totalCredit = 0;
    float sum = 0.0f;

    for (i = 0; i < len; i++)
    {
        void* gradePtr = smmdb_getData(listNo, i);
        int credit = smmObj_getObjectCredit(gradePtr);

        sum += smmObj_getGradeScore(smmObj_getObjectGrade(gradePtr)) * credit;
        totalCredit += credit;
    }

    if (totalCredit == 0)
        return 0.0f;
    return sum / totalCredit;
}


void printGrades(int player)
{
    int i;
    int listNo = LISTNO_OFFSET_GRADE + player;
    int len = smmdb_len(listNo);

    printf("\n------------------- Grade history of %s -------------------\n", smm_players[player].name);
    if (len == 0)
        printf(" (no lecture taken yet)\n");

    for (i = 0; i < len; i++)
    {
        void* gradePtr = smmdb_getData(listNo, i);
        printf(" %2i. %s : credit %i, grade %s\n",
               i + 1,
               smmObj_getObjectName(gradePtr),
               smmObj_getObjectCredit(gradePtr),
               smmObj_getGradeName(smmObj_getObjectGrade(gradePtr)));
    }
    printf(" total credit : %i, average grade : %.2f\n", smm_players[player].credit, calcAverageGrade(player));
    printf("--------------------------------------------------------------\n");
}


int rolldie(int player)
{
    int c;
    int result;

    printf(" Press any key to roll a die (press g to see grade): ");
    c = getUserChar();

    if (c == 'g' || c == 'G')
        printGrades(player);

    result = rand() % MAX_DIE + 1;
    printf(" --> die result : %i\n", result);

    return result;
}


//step 칸만큼 이동 (거치는 노드 이름 출력, 집을 지나면 에너지 보충, 졸업 조건 확인)
void goForward(int player, int step)
{
    int i;
    smm_player_t* p = &smm_players[player];

    printf(" %s moves : %s", p->name, smmObj_getObjectName(smmdb_getData(LISTNO_NODE, p->position)));

    for (i = 0; i < step; i++)
    {
        void* nodePtr;

        p->position = (p->position + 1) % board_nr;
        nodePtr = smmdb_getData(LISTNO_NODE, p->position);
        printf(" -> %s", smmObj_getObjectName(nodePtr));

        if (smmObj_getObjectType(nodePtr) == SMMNODE_TYPE_HOME)
        {
            p->energy += smmObj_getObjectEnergy(nodePtr);
            printf("(energy +%i)", smmObj_getObjectEnergy(nodePtr));

            //졸업 학점을 채우고 집으로 이동하면 즉시 종료
            if (p->credit >= GRADUATE_CREDIT)
            {
                p->flag_graduate = 1;
                break;
            }
        }
    }
    printf("\n");
}


//실험중 상태의 플레이어가 실험을 시도
void doExperiment(int player)
{
    smm_player_t* p = &smm_players[player];
    void* labPtr = smmdb_getData(LISTNO_NODE, p->position);
    int die;

    printf(" %s is in experiment at %s (success threshold : %i)\n",
           p->name, smmObj_getObjectName(labPtr), p->exp_threshold);

    die = rolldie(player);
    p->energy -= smmObj_getObjectEnergy(labPtr);   //실험 시도마다 에너지 소요 (음수 가능)

    if (die >= p->exp_threshold)
    {
        p->flag_experiment = 0;
        printf(" -> Experiment SUCCESS! (energy -%i, now %i) %s can move from the next turn.\n",
               smmObj_getObjectEnergy(labPtr), p->energy, p->name);
    }
    else
    {
        printf(" -> Experiment failed... (energy -%i, now %i) %s stays in the lab.\n",
               smmObj_getObjectEnergy(labPtr), p->energy, p->name);
    }
}


//action code when a player stays at a node
void actionNode(int player)
{
    smm_player_t* p = &smm_players[player];
    void* nodePtr = smmdb_getData(LISTNO_NODE, p->position);
    int type = smmObj_getObjectType(nodePtr);
    char* nodeName = smmObj_getObjectName(nodePtr);
    int credit = smmObj_getObjectCredit(nodePtr);
    int energy = smmObj_getObjectEnergy(nodePtr);

    printf(" [%s] arrived at %s (%s)\n", p->name, nodeName, smmObj_getTypeName(type));

    switch (type)
    {
        case SMMNODE_TYPE_LECTURE:
        {
            int c;

            if (findGrade(player, nodeName) != NULL)
            {
                printf(" -> %s already took %s. Cannot take it again.\n", p->name, nodeName);
                break;
            }
            if (p->energy < energy)
            {
                printf(" -> Not enough energy to take %s (needed %i, current %i).\n", nodeName, energy, p->energy);
                break;
            }

            do
            {
                printf(" -> Take lecture %s (credit %i, energy %i)? (y: take / n: drop) : ", nodeName, credit, energy);
                c = getUserChar();
            } while (c != 'y' && c != 'Y' && c != 'n' && c != 'N');

            if (c == 'y' || c == 'Y')
            {
                smmGrade_e grade;

                p->energy -= energy;
                p->credit += credit;
                grade = takeLecture(player, nodeName, credit);
                printf(" -> %s took %s! grade : %s (credit %i, energy %i)\n",
                       p->name, nodeName, smmObj_getGradeName(grade), p->credit, p->energy);
            }
            else
            {
                printf(" -> %s dropped %s.\n", p->name, nodeName);
            }
            break;
        }

        case SMMNODE_TYPE_RESTAURANT:
            p->energy += energy;
            printf(" -> Let's eat! energy +%i (now %i)\n", energy, p->energy);
            break;

        case SMMNODE_TYPE_LABORATORY:
            //실험중 상태가 아니면 단순히 머무르기만 함
            printf(" -> Just visiting the lab. (not in experiment)\n");
            break;

        case SMMNODE_TYPE_HOME:
            //에너지 보충은 goForward에서 집에 도달할 때 이미 처리함
            printf(" -> Home sweet home. (energy %i)\n", p->energy);
            break;

        case SMMNODE_TYPE_GOTOLAB:
        {
            int labPos = findNodeByType(SMMNODE_TYPE_LABORATORY);

            if (labPos < 0)
            {
                printf(" -> There is no laboratory on the board.\n");
                break;
            }
            p->flag_experiment = 1;
            p->exp_threshold = rand() % MAX_DIE + 1;
            p->position = labPos;
            printf(" -> Experiment time! %s goes to %s. (success threshold : %i)\n",
                   p->name, smmObj_getObjectName(smmdb_getData(LISTNO_NODE, labPos)), p->exp_threshold);
            break;
        }

        case SMMNODE_TYPE_FOODCHANCE:
        {
            void* foodPtr;

            if (food_nr <= 0)
            {
                printf(" -> No food card.\n");
                break;
            }
            printf(" -> Food chance! Press any key to pick a food card: ");
            getUserChar();

            foodPtr = smmdb_getData(LISTNO_FOODCARD, rand() % food_nr);
            p->energy += smmObj_getObjectEnergy(foodPtr);
            printf(" -> %s picked [%s] : energy %+i (now %i)\n",
                   p->name, smmObj_getObjectName(foodPtr), smmObj_getObjectEnergy(foodPtr), p->energy);
            break;
        }

        case SMMNODE_TYPE_FESTIVAL:
        {
            void* festPtr;

            if (festival_nr <= 0)
            {
                printf(" -> No festival card.\n");
                break;
            }
            festPtr = smmdb_getData(LISTNO_FESTCARD, rand() % festival_nr);
            printf(" -> Festival! Mission for %s : %s\n", p->name, smmObj_getObjectName(festPtr));
            printf(" -> Press any key when the mission is completed: ");
            getUserChar();
            break;
        }

        default:
            break;
    }
}



int main(int argc, const char * argv[]) {

    FILE* fp;
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
    int initEnergy;
    int turn;
    int winner;
    void* objPtr;

    board_nr = 0;
    food_nr = 0;
    festival_nr = 0;

    srand((unsigned int)time(NULL));


    //1. import parameters ---------------------------------------------------------------------------------
    //1-1. boardConfig
    if ((fp = fopen(BOARDFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", BOARDFILEPATH);
        getchar();
        return -1;
    }

    printf("Reading board component......\n");
    while (fscanf(fp, "%199s %i %i %i", name, &type, &credit, &energy) == 4) //read a node parameter set
    {
        //store the parameter set
        objPtr = smmObj_genObject(name, SMMNODE_OBJTYPE_BOARD, type, credit, energy, 0);
        if (objPtr == NULL || smmdb_addTail(LISTNO_NODE, objPtr) != 0)
        {
            printf("[ERROR] failed to store board node %s\n", name);
            fclose(fp);
            return -1;
        }
    }
    fclose(fp);
    board_nr = smmdb_len(LISTNO_NODE);
    printf("Total number of board nodes : %i\n", board_nr);

    if (board_nr == 0)
    {
        printf("[ERROR] board has no node!\n");
        return -1;
    }
    for (turn = 0; turn < board_nr; turn++)
    {
        objPtr = smmdb_getData(LISTNO_NODE, turn);
        printf(" => %2i. %s (%s), credit %i, energy %i\n", turn,
               smmObj_getObjectName(objPtr),
               smmObj_getTypeName(smmObj_getObjectType(objPtr)),
               smmObj_getObjectCredit(objPtr),
               smmObj_getObjectEnergy(objPtr));
    }


    //1-2. food card config
    if ((fp = fopen(FOODFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FOODFILEPATH);
        return -1;
    }

    printf("\n\nReading food card component......\n");
    while (fscanf(fp, "%199s %i", name, &energy) == 2) //read a food parameter set
    {
        //store the parameter set
        objPtr = smmObj_genObject(name, SMMNODE_OBJTYPE_FOOD, 0, 0, energy, 0);
        if (objPtr == NULL || smmdb_addTail(LISTNO_FOODCARD, objPtr) != 0)
        {
            printf("[ERROR] failed to store food card %s\n", name);
            fclose(fp);
            return -1;
        }
    }
    fclose(fp);
    food_nr = smmdb_len(LISTNO_FOODCARD);
    printf("Total number of food cards : %i\n", food_nr);


    //1-3. festival card config
    if ((fp = fopen(FESTFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FESTFILEPATH);
        return -1;
    }

    printf("\n\nReading festival card component......\n");
    while (fscanf(fp, "%199s", name) == 1) //read a festival card string
    {
        //store the parameter set
        objPtr = smmObj_genObject(name, SMMNODE_OBJTYPE_FEST, 0, 0, 0, 0);
        if (objPtr == NULL || smmdb_addTail(LISTNO_FESTCARD, objPtr) != 0)
        {
            printf("[ERROR] failed to store festival card %s\n", name);
            fclose(fp);
            return -1;
        }
    }
    fclose(fp);
    festival_nr = smmdb_len(LISTNO_FESTCARD);
    printf("Total number of festival cards : %i\n", festival_nr);



    //2. Player configuration ---------------------------------------------------------------------------------
    do
    {
        //input player number to player_nr
        int ret;

        printf("\ninput player no. (1~%i): ", MAX_PLAYER);
        ret = scanf("%i", &player_nr);
        if (ret == EOF)
        {
            printf("\n[INFO] input stream is closed. Exit the game.\n");
            return -1;
        }
        if (ret != 1)
            player_nr = 0;
        clearInputLine();
    }
    while (player_nr <= 0 || player_nr > MAX_PLAYER);

    //시작 에너지 = 집 노드(첫번째 노드)의 보충 에너지
    initEnergy = smmObj_getObjectEnergy(smmdb_getData(LISTNO_NODE, 0));
    if (generatePlayers(player_nr, initEnergy) != 0)
        return -1;



    //3. SM Marble game starts ---------------------------------------------------------------------------------
    turn = 0;
    while (isGraduated() < 0) //is anybody graduated?
    {
        int die_result;

        //4-1. initial printing
        printPlayerStatus();
        printf("\n>>> %s's turn <<<\n", smm_players[turn].name);

        if (smm_players[turn].flag_experiment)
        {
            //4-2'. in experiment : try the experiment instead of moving
            doExperiment(turn);
        }
        else
        {
            //4-2. die rolling (if not in experiment)
            die_result = rolldie(turn);

            //4-3. go forward
            goForward(turn, die_result);

            //4-4. take action at the destination node of the board
            if (smm_players[turn].flag_graduate == 0)
                actionNode(turn);
        }

        //4-5. next turn
        turn = (turn + 1) % player_nr;
    }


    //5. game end ---------------------------------------------------------------------------------
    winner = isGraduated();
    printf("\n\n****************************************************************\n");
    printf(" GAME OVER! %s graduated with %i credits!\n", smm_players[winner].name, smm_players[winner].credit);
    printf("****************************************************************\n");
    printGrades(winner);

    free(smm_players);

    printf("\nPress Enter to exit...");
    getchar();

    return 0;
}
