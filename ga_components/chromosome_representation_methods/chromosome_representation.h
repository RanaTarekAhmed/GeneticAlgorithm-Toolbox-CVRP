//
// Created by youse on 10/18/2026.
//

#ifndef PROJECT_CHROMOSOME_REPRESENTATION_H
#define PROJECT_CHROMOSOME_REPRESENTATION_H

class chromosome_representation
{
public:
    virtual void encode() = 0;
    virtual void decode() = 0;
    virtual ~chromosome_representation() = default;
};

#endif //PROJECT_CHROMOSOME_REPRESENTATION_H
