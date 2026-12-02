#pragma once
#include <cmath>
namespace msb::rbx {
struct Vector3 { float x{},y{},z{}; constexpr Vector3 operator+(Vector3 b)const{return{x+b.x,y+b.y,z+b.z};} constexpr Vector3 operator-(Vector3 b)const{return{x-b.x,y-b.y,z-b.z};} constexpr Vector3 operator*(float s)const{return{x*s,y*s,z*s};} constexpr Vector3 operator/(float s)const{return{x/s,y/s,z/s};} constexpr float dot(Vector3 b)const{return x*b.x+y*b.y+z*b.z;} constexpr Vector3 cross(Vector3 b)const{return{y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};} float magnitude()const{return std::sqrt(dot(*this));} Vector3 unit()const{float m=magnitude();return m>0?*this/m:Vector3{};} static Vector3 lerp(Vector3 a,Vector3 b,float t){return a+(b-a)*t;} };
struct Color3 {float r{},g{},b{};static Color3 fromRGB(int r,int g,int b){return{r/255.f,g/255.f,b/255.f};}};
struct CFrame {Vector3 position{},rotation{};static CFrame identity(){return{};}static CFrame at(Vector3 p){return{p,{}};}CFrame translated(Vector3 p)const{return{position+p,rotation};}};
}
