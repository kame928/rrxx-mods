#pragma once
#include <cmath>
inline int ropeLevel(float x,float z,float y,float cx,float cz){
 if(!(y>-28&&y< -11))return 0;
 bool alongX=std::abs(x)>std::abs(z);
 float wall=alongX?x:z,eye=alongX?cx:cz;
 if(std::abs(wall)<24||std::abs(wall)>35||eye*wall<=wall*wall)return 0;
 return y< -17.3f?2:1;
}
