//
//  smm_object.h
//  SMMarble object
//
//  Created by Juyeop Kim on 2023/11/05.
//

#ifndef smm_object_h
#define smm_object_h

/* node type :
    lecture,
    restaurant,
    laboratory,
    home,
    experiment,
    foodChance,
    festival
*/


/* grade :
    A+,
    A0,
    A-,
    B+,
    B0,
    B-,
    C+,
    C0,
    C-
*/s



//object generation
void smmObj_genNode(char* name, int type, int credit, int energy);



//member retrieving
char* smmObj_getNodeName(int idx);
int smmObj_getNodeType(int idx);
int smmObj_getNodeCredit(int idx);
int smmObj_getNodeEnergy(int idx);

//element to string
char* smmObj_getNodeName(smmNode_e type);
char* smmObj_getGradeName(smmGrade_e grade);

