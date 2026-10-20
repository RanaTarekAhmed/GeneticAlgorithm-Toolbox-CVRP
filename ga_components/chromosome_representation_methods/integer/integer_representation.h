//
// Created by youse on 10/19/2026.
//

#ifndef PROJECT_INTEGER_REPRESENTATION_H
#define PROJECT_INTEGER_REPRESENTATION_H
#include "..\chromosome_representation.h"

class integer_representation: public chromosome_representation
{
public:
    void encode() override;
    void decode() override;
};

#endif //PROJECT_INTEGER_REPRESENTATION_H
