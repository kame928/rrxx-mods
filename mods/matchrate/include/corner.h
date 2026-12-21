#pragma once
#include <cmath>
inline bool nearCorner(float x,float z,float cx,float cz){
 if(!(std::abs(x)>22&&std::abs(z)>22&&std::abs(x)<38&&std::abs(z)<38))return false;
 float dx=x*cx>0?std::abs(cx):-std::abs(cx);
 float dz=z*cz>0?std::abs(cz):-std::abs(cz);
 return (dx>28.79f||dz>28.79f)&&dx+dz>0.20f*(std::abs(cx)+std::abs(cz));
}
