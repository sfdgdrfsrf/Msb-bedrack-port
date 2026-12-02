#include "roblox/ValueTypes.hpp"
#include <cassert>
#include <cmath>
int main(){using msb::rbx::Vector3;const auto a=Vector3{3,4,0};assert(std::fabs(a.magnitude()-5.0f)<0.0001f);const auto b=a+Vector3{1,0,0};assert(b.x==4&&b.y==4&&b.z==0);const auto c=a.cross(Vector3{0,1,0});assert(c.z==3);const auto n=a.unit();assert(std::fabs(n.magnitude()-1.0f)<0.0001f);const auto mid=Vector3::lerp({0,0,0},{10,0,0},0.5f);assert(mid.x==5);return 0;}
