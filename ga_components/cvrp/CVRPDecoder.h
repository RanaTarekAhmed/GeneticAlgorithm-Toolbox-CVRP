//
// Created by m.matar on 10/23/2026.
//

#ifndef GENETICALGORITHM_TOOLBOX_CVRPDECODER_H
#define GENETICALGORITHM_TOOLBOX_CVRPDECODER_H
#include "CVRPData.h"

#include <vector>

class CVRPDecoder
{
public:
    explicit CVRPDecoder(const CVRPData& data);

    CVRPSolution decode(const std::vector<int>& chromosome) const;

    bool isValidChromosome(const std::vector<int>& chromosome) const;

private:
    const CVRPData& data;

    void validateData() const;
};

#endif //GENETICALGORITHM_TOOLBOX_CVRPDECODER_H