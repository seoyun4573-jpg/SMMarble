//
//  smm_object.h
//  SMMarble object
//
//  Created by Juyeop Kim on 2023/11/05.
//

#ifndef smm_object_h
#define smm_object_h

/* node type */
#define SMMNODE_TYPE_LECTURE        0   //강의
#define SMMNODE_TYPE_RESTAURANT     1   //식당
#define SMMNODE_TYPE_LABORATORY     2   //실험실
#define SMMNODE_TYPE_HOME           3   //집
#define SMMNODE_TYPE_GOTOLAB        4   //실험 (실험실로 이동)
#define SMMNODE_TYPE_FOODCHANCE     5   //보충찬스
#define SMMNODE_TYPE_FESTIVAL       6   //축제

#define MAX_NODETYPE                7

/* object type : 하나의 구조체로 여러 종류의 객체를 표현하기 위한 구분값 */
#define SMMNODE_OBJTYPE_BOARD       0   //보드 칸
#define SMMNODE_OBJTYPE_FOOD        1   //음식 카드
#define SMMNODE_OBJTYPE_FEST        2   //축제 카드
#define SMMNODE_OBJTYPE_GRADE       3   //수강 이력(성적)

/* grade */
typedef enum smmGrade {
    smmGrade_Ap = 0,    //A+
    smmGrade_A0,        //A0
    smmGrade_Am,        //A-
    smmGrade_Bp,        //B+
    smmGrade_B0,        //B0
    smmGrade_Bm,        //B-
    smmGrade_Cp,        //C+
    smmGrade_C0,        //C0
    smmGrade_Cm         //C-
} smmGrade_e;

#define MAX_GRADE                   9


//object generation
void* smmObj_genObject(char* name, int objType, int type, int credit, int energy, smmGrade_e grade);

//member retrieving
char* smmObj_getObjectName(void* ptr);
int smmObj_getObjectObjType(void* ptr);
int smmObj_getObjectType(void* ptr);
int smmObj_getObjectCredit(void* ptr);
int smmObj_getObjectEnergy(void* ptr);
smmGrade_e smmObj_getObjectGrade(void* ptr);

//element to string / value
char* smmObj_getTypeName(int type);
char* smmObj_getGradeName(smmGrade_e grade);
float smmObj_getGradeScore(smmGrade_e grade);

#endif /* smm_object_h */
