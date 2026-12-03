//
//  smm_node.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include "smm_common.h"
#include "smm_object.h"
#include <string.h>

#define MAX_NODETYPE    7
#define MAX_GRADE       9

#define MAX_NODE        50

#define SMNODE_TYPE_LECTURE      0
#define SMNODE_TYPE_RESTAURANT   1
#define SMNODE_TYPE_LABORATORY   2
#define SMNODE_TYPE_HOME         3
#define SMNODE_TYPE_GOTOLAB      4
#define SMNODE_TYPE_FOODCHANCE   5
#define SMNODE_TYPE_FESTIVAL     6

#define SMMODE_GRADE_APLUS       0
#define SMMODE_GRADE_AZERO       1
#define SMMODE_GRADE_AMINUS      2
#define SMMODE_GRADE_BPLUS       3
#define SMMODE_GRADE_BZERO       4
#define SMMODE_GRADE_BMINUS      5
#define SMMODE_GRADE_CPLUS       6
#define SMMODE_GRADE_CZERO       7
#define SMMODE_GRADE_CMINUS      8

static char smmNodeName[MAX_NODETYPE][MAX_CHARNAME] = {

    "lecture",
    "restaurant",
    "laboratory",
    "home",
    "gotolab",
    "foodchance",
    "festival"
};

static char smmGradeName[MAX_GRADE][MAX_CHARNAME] = {

    "A+",
    "A0",
    "A-",
    "B+",
    "B0",
    "B-",
    "C+",
    "C0",
    "C-"
};
    
#if 0
static char board_name[MAX_NODE][MAX_CHARNAME];
static int board_type[MAX_NODE];
static int board_credit[MAX_NODE];
static int board_enery[MAX_NODE];
#endif

typedef struct smmObj_node {
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int enery;
    int grade;
} smmObj_nodeGrade_t;



#if 0
smmObj_node_t smmObj_boardNOde[MAX_NODE];


static int board_nr=0;
#endif


//object generation
void* smmObj_genNodeGradeObj(char* name, int type, int credit, int energy, int grade)
{
    smmObj_nodeGrade_t* ptr = malloc(sizeof(smmObj_nodeGrade_t));

    strcpy(&ptr->name[0], name);
    ptr->type = type;
    ptr->credit = credit;
    ptr->energy = energy;
    ptr->grade = grade;
}

//member retrieving
char* smmObj_getNodeName(void *ptr)
{
    smmObj_nodeGrade_t* oPtr = ptr;
    return $ptr -> name[0];
}

int smmObj_getNodeType(void *ptr)
{
    smmObj_nodeGrade_t* oPtr = ptr;
    return $ptr -> type;
}

int smmObj_getNodeCredit(void *ptr)
{
    smmObj_nodeGrade_t* oPtr = ptr;
    return $ptr -> credit;
}

int smmObj_getNodeEnergy(void *ptr)
{
    smmObj_nodeGrade_t* oPtr = ptr;
    return $ptr -> energy;

//element to string
char* smmObj_getNodeName(smmNode_e type)
{
    return smmNodeName[type];
}

char* smmObj_getGradeName(smmGrade_e grade)
{
    return smmGradeName[grade];
}

