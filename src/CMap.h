/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CMAP_H
#define SEMESTRAL_CMAP_H

#include "CField.h"
#include <cstddef>
#include <vector>

class CMap {
  public:
    CMap(size_t width, size_t height)
    :   m_fields{height, std::vector<CField>(width)} {};
    CMap(const CMap & other) = default;
    CMap & operator= (const CMap & other) = delete;
    ~CMap() = default;

  private:
    std::vector<std::vector<CField>> m_fields;
};


#endif //SEMESTRAL_CMAP_H
