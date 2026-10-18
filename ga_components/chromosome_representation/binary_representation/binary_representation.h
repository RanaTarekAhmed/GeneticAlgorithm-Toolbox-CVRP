//
// Created by youse on 10/18/2026.
//

#ifndef PROJECT_BINARY_REPRESENTATION_H
#define PROJECT_BINARY_REPRESENTATION_H
#include "..\chromosome_representation.h"

class binary_representation : public chromosome_representation
{
public:
    void decode() override;
    void encode() override;
};

#endif //PROJECT_BINARY_REPRESENTATION_H
