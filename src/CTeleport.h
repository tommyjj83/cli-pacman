/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CTELEPORT_H
#define SEMESTRAL_CTELEPORT_H

#include "CStaticItem.h"
#include "CPosition.h"
#include <cstddef>

class CTeleport : public CStaticItem {
  public:
    CTeleport(const CPosition & first_position, const CPosition & second_position, size_t time_left)
    : CStaticItem(first_position, time_left),
      m_second_position{second_position} {};

    CStaticItem & use() override;
    void print() override;

  private:
    CPosition m_second_position;
};


#endif //SEMESTRAL_CTELEPORT_H
