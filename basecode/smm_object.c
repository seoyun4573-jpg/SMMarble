//
//  smm_node.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include "smm_common.h"
#include "smm_object.h"
#include <string.h>

/* 주의 : 이 파일에서는 표준 입출력을 사용하지 않음 (입출력은 main.c에서만) */

static char smmNodeName[MAX_NODETYPE][MAX_CHARNAME] = {
    "lecture",
    "restaurant",
    "laboratory",
    "home",
    "gotoLab",
    "foodChance",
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

static float smmGradeScore[MAX_GRADE] = {
    4.3f, 4.0f, 3.7f,
    3.3f, 3.0f, 2.7f,
    2.3f, 2.0f, 1.7f
};


/* 보드 칸, 음식 카드, 축제 카드, 수강 이력을 모두 표현하는 하나의 구조체
   (구조체 정의는 이 파일 안에서만 보이도록 함 : data encapsulation) */
typedef struct smmObject {
    char name[MAX_CHARNAME];    //이름 (노드 이름, 음식 이름, 축제 미션, 강의 이름)
    int objType;                //객체 종류 (SMMNODE_OBJTYPE_xxx)
    int type;                   //노드 유형 (SMMNODE_TYPE_xxx)
    int credit;                 //학점
    int energy;                 //소요/보충 에너지
    smmGrade_e grade;           //성적 (수강 이력일 때만 사용)
} smmObject_t;


//object generation
void* smmObj_genObject(char* name, int objType, int type, int credit, int energy, smmGrade_e grade)
{
    smmObject_t* ptr = (smmObject_t*)malloc(sizeof(smmObject_t));

    if (ptr == NULL)
        return NULL;

    strncpy(ptr->name, name, MAX_CHARNAME - 1);
    ptr->name[MAX_CHARNAME - 1] = '\0';
    ptr->objType = objType;
    ptr->type = type;
    ptr->credit = credit;
    ptr->energy = energy;
    ptr->grade = grade;

    return (void*)ptr;
}


//member retrieving
char* smmObj_getObjectName(void* ptr)
{
    smmObject_t* objPtr = (smmObject_t*)ptr;
    return objPtr->name;
}

int smmObj_getObjectObjType(void* ptr)
{
    smmObject_t* objPtr = (smmObject_t*)ptr;
    return objPtr->objType;
}

int smmObj_getObjectType(void* ptr)
{
    smmObject_t* objPtr = (smmObject_t*)ptr;
    return objPtr->type;
}

int smmObj_getObjectCredit(void* ptr)
{
    smmObject_t* objPtr = (smmObject_t*)ptr;
    return objPtr->credit;
}

int smmObj_getObjectEnergy(void* ptr)
{
    smmObject_t* objPtr = (smmObject_t*)ptr;
    return objPtr->energy;
}

smmGrade_e smmObj_getObjectGrade(void* ptr)
{
    smmObject_t* objPtr = (smmObject_t*)ptr;
    return objPtr->grade;
}


//element to string / value
char* smmObj_getTypeName(int type)
{
    if (type < 0 || type >= MAX_NODETYPE)
        return "unknown";
    return smmNodeName[type];
}

char* smmObj_getGradeName(smmGrade_e grade)
{
    if (grade < 0 || grade >= MAX_GRADE)
        return "??";
    return smmGradeName[grade];
}

float smmObj_getGradeScore(smmGrade_e grade)
{
    if (grade < 0 || grade >= MAX_GRADE)
        return 0.0f;
    return smmGradeScore[grade];
}
