#include "handinfo.h"

HandInfo::HandInfo()
    : type(HandInfo::Invalid)
    , mainPoint(0)
    , chainLength(0)
    , cardCount(0)
{
}

bool HandInfo::isValid() const
{
    return type != HandInfo::Invalid;
}
