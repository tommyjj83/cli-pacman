/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CCOIN_H
#define SEMESTRAL_CCOIN_H

#include <cstddef>
#include "CStaticItem.h"

class CCoin : public CStaticItem {
  public:
    CStaticItem & use();
};


#endif //SEMESTRAL_CCOIN_H
