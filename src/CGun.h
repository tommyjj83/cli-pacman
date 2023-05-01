/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CGUN_H
#define SEMESTRAL_CGUN_H

#include "CStaticItem.h"

class CGun : public CStaticItem {
  public:
    CGun(const CPosition & position, size_t time_left)
    : CStaticItem(position, time_left) {}

    void print() override;
    CStaticItem & use() override;
};


#endif //SEMESTRAL_CGUN_H
