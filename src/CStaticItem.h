/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CSTATICITEM_H
#define SEMESTRAL_CSTATICITEM_H

#include <cstddef>
#include "CPosition.h"

class CStaticItem {
  public:
    CStaticItem(const CPosition & position, size_t time_left)
    :   m_position{position},
        m_time_left{time_left} {};

    CStaticItem(const CStaticItem & other) = default;
    CStaticItem & operator= (const CStaticItem & other) = delete;
    ~CStaticItem() = default;

    virtual void print() = 0;
    virtual CStaticItem & use() = 0;

  private:
    size_t m_time_left;
    CPosition m_position;
};


#endif //SEMESTRAL_CSTATICITEM_H
