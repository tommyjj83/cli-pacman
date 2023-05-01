/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CFIELD_H
#define SEMESTRAL_CFIELD_H

#include "CStaticItem.h"

class CField {
  public:
    void add_item(const CStaticItem & item);

  private:
    CStaticItem * m_item;
};


#endif //SEMESTRAL_CFIELD_H
