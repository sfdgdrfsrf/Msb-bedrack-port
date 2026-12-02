#include "RobloxApi.hpp"
#include "ValueTypes.hpp"
#include <lualib.h>
#include <string>

namespace msb::rbx {
namespace {
Vector3 readVector(lua_State* L,int i){
 luaL_checktype(L,i,LUA_TTABLE);
 lua_getfield(L,i,"X");if(lua_isnil(L,-1)){lua_pop(L,1);lua_getfield(L,i,"x");}
 float x=static_cast<float>(luaL_checknumber(L,-1));lua_pop(L,1);
 lua_getfield(L,i,"Y");if(lua_isnil(L,-1)){lua_pop(L,1);lua_getfield(L,i,"y");}
 float y=static_cast<float>(luaL_checknumber(L,-1));lua_pop(L,1);
 lua_getfield(L,i,"Z");if(lua_isnil(L,-1)){lua_pop(L,1);lua_getfield(L,i,"z");}
 float z=static_cast<float>(luaL_checknumber(L,-1));lua_pop(L,1);return{x,y,z};
}
void pushVector(lua_State* L,Vector3 v){
 lua_createtable(L,0,6);
 lua_pushnumber(L,v.x);lua_setfield(L,-2,"X");lua_pushnumber(L,v.y);lua_setfield(L,-2,"Y");lua_pushnumber(L,v.z);lua_setfield(L,-2,"Z");
 lua_pushnumber(L,v.x);lua_setfield(L,-2,"x");lua_pushnumber(L,v.y);lua_setfield(L,-2,"y");lua_pushnumber(L,v.z);lua_setfield(L,-2,"z");
 luaL_getmetatable(L,"MSB.Vector3");lua_setmetatable(L,-2);
}
int vectorNew(lua_State* L){pushVector(L,{static_cast<float>(luaL_optnumber(L,1,0)),static_cast<float>(luaL_optnumber(L,2,0)),static_cast<float>(luaL_optnumber(L,3,0))});return 1;}
int vectorIndex(lua_State* L){
 auto v=readVector(L,1);const char* k=luaL_checkstring(L,2);std::string key(k);
 if(key=="Magnitude"){lua_pushnumber(L,v.magnitude());return 1;}
 if(key=="Unit"){pushVector(L,v.unit());return 1;}
 if(key=="Dot"){lua_pushcfunction(L,[](lua_State*S)->int{lua_pushnumber(S,readVector(S,1).dot(readVector(S,2)));return 1;},"Vector3.Dot");return 1;}
 if(key=="Cross"){lua_pushcfunction(L,[](lua_State*S)->int{pushVector(S,readVector(S,1).cross(readVector(S,2)));return 1;},"Vector3.Cross");return 1;}
 if(key=="Lerp"){lua_pushcfunction(L,[](lua_State*S)->int{pushVector(S,Vector3::lerp(readVector(S,1),readVector(S,2),static_cast<float>(luaL_checknumber(S,3))));return 1;},"Vector3.Lerp");return 1;}
 lua_pushnil(L);return 1;
}
int vectorAdd(lua_State*L){pushVector(L,readVector(L,1)+readVector(L,2));return 1;}
int vectorSub(lua_State*L){pushVector(L,readVector(L,1)-readVector(L,2));return 1;}
int vectorMul(lua_State*L){if(lua_type(L,1)==LUA_TNUMBER)pushVector(L,readVector(L,2)*static_cast<float>(lua_tonumber(L,1)));else pushVector(L,readVector(L,1)*static_cast<float>(luaL_checknumber(L,2)));return 1;}
int vectorDiv(lua_State*L){float n=static_cast<float>(luaL_checknumber(L,2));if(n==0){luaL_error(L,"Vector3 division by zero");return 0;}pushVector(L,readVector(L,1)/n);return 1;}
int vectorString(lua_State*L){auto v=readVector(L,1);lua_pushfstring(L,"%.3f, %.3f, %.3f",v.x,v.y,v.z);return 1;}

int cframeAngles(lua_State*L){Vector3 r{static_cast<float>(luaL_optnumber(L,1,0)),static_cast<float>(luaL_optnumber(L,2,0)),static_cast<float>(luaL_optnumber(L,3,0))};lua_createtable(L,0,2);pushVector(L,{});lua_setfield(L,-2,"Position");pushVector(L,r);lua_setfield(L,-2,"Rotation");luaL_getmetatable(L,"MSB.CFrame");lua_setmetatable(L,-2);return 1;}
int cframeNew(lua_State*L){
 Vector3 p{};if(lua_gettop(L)>=3)p={static_cast<float>(luaL_checknumber(L,1)),static_cast<float>(luaL_checknumber(L,2)),static_cast<float>(luaL_checknumber(L,3))};else if(lua_gettop(L)>=1&&lua_istable(L,1))p=readVector(L,1);
 lua_createtable(L,0,2);pushVector(L,p);lua_setfield(L,-2,"Position");pushVector(L,{});lua_setfield(L,-2,"Rotation");luaL_getmetatable(L,"MSB.CFrame");lua_setmetatable(L,-2);return 1;
}
int cframeIndex(lua_State*L){const char*k=luaL_checkstring(L,2);if(std::string(k)=="p"||std::string(k)=="Position"){lua_getfield(L,1,"Position");return 1;}if(std::string(k)=="LookVector"){pushVector(L,{0,0,-1});return 1;}lua_pushnil(L);return 1;}
int cframeMul(lua_State*L){lua_getfield(L,1,"Position");auto a=readVector(L,-1);lua_pop(L,1);lua_getfield(L,2,"Position");auto b=readVector(L,-1);lua_pop(L,1);lua_getfield(L,1,"Rotation");auto ar=readVector(L,-1);lua_pop(L,1);lua_getfield(L,2,"Rotation");auto br=readVector(L,-1);lua_pop(L,1);lua_createtable(L,0,2);pushVector(L,a+b);lua_setfield(L,-2,"Position");pushVector(L,ar+br);lua_setfield(L,-2,"Rotation");luaL_getmetatable(L,"MSB.CFrame");lua_setmetatable(L,-2);return 1;}
int colorNew(lua_State*L){lua_createtable(L,0,3);lua_pushnumber(L,luaL_optnumber(L,1,0));lua_setfield(L,-2,"R");lua_pushnumber(L,luaL_optnumber(L,2,0));lua_setfield(L,-2,"G");lua_pushnumber(L,luaL_optnumber(L,3,0));lua_setfield(L,-2,"B");return 1;}
int colorRGB(lua_State*L){lua_createtable(L,0,3);lua_pushnumber(L,luaL_checkinteger(L,1)/255.0);lua_setfield(L,-2,"R");lua_pushnumber(L,luaL_checkinteger(L,2)/255.0);lua_setfield(L,-2,"G");lua_pushnumber(L,luaL_checkinteger(L,3)/255.0);lua_setfield(L,-2,"B");return 1;}

void detachFromParent(lua_State*L,int child){
 child=lua_absindex(L,child);lua_getfield(L,child,"Parent");
 if(lua_istable(L,-1)){lua_getfield(L,-1,"Children");if(lua_istable(L,-1)){
  int children=lua_absindex(L,-1);
  for(int i=1;i<=512;i++){lua_rawgeti(L,children,i);if(lua_isnil(L,-1)){lua_pop(L,1);break;}bool match=lua_rawequal(L,-1,child)!=0;lua_pop(L,1);if(match){
   for(int j=i;j<512;j++){lua_rawgeti(L,children,j+1);bool endOfList=lua_isnil(L,-1);lua_rawseti(L,children,j);if(endOfList)break;}
   break;
  }}
 }lua_pop(L,1);}lua_pop(L,1);
}
int instanceIndex(lua_State*L){lua_getfield(L,LUA_REGISTRYINDEX,"MSB.InstanceMethods");lua_pushvalue(L,2);lua_rawget(L,-2);if(!lua_isnil(L,-1))return 1;lua_pop(L,2);lua_pushvalue(L,2);lua_rawget(L,1);return 1;}
int instanceNewIndex(lua_State*L){
 const char*k=luaL_checkstring(L,2);
 if(std::string(k)=="Parent"){
  lua_getfield(L,1,"Parent");bool same=lua_rawequal(L,-1,3)!=0;lua_pop(L,1);if(same)return 0;
  detachFromParent(L,1);lua_pushstring(L,"Parent");lua_pushvalue(L,3);lua_rawset(L,1);
  if(lua_istable(L,3)){lua_getfield(L,3,"Children");if(lua_istable(L,-1)){int slot=1;for(;slot<512;slot++){lua_rawgeti(L,-1,slot);bool nil=lua_isnil(L,-1);lua_pop(L,1);if(nil)break;}lua_pushvalue(L,1);lua_rawseti(L,-2,slot);}lua_pop(L,1);}return 0;
 }
 lua_pushvalue(L,2);lua_pushvalue(L,3);lua_rawset(L,1);return 0;
}
int instanceIsA(lua_State*L){lua_getfield(L,1,"ClassName");const char*c=lua_tostring(L,-1);const std::string cls=c?c:"";const std::string want=luaL_checkstring(L,2);lua_pushboolean(L,cls==want||want=="Instance"||(want=="BasePart"&&(cls=="Part"||cls=="MeshPart"||cls=="SpawnLocation"))||(want=="Model"&&cls=="Model")||(want=="Player"&&cls=="Player"));return 1;}
int instanceFind(lua_State*L){const char*w=luaL_checkstring(L,2);lua_getfield(L,1,"Children");if(lua_istable(L,-1)){for(int i=1;i<512;i++){lua_rawgeti(L,-1,i);if(lua_isnil(L,-1)){lua_pop(L,1);break;}lua_getfield(L,-1,"Name");const char*n=lua_tostring(L,-1);bool match=n&&std::string(n)==w;lua_pop(L,1);if(match)return 1;lua_pop(L,1);}}lua_pop(L,1);lua_pushnil(L);return 1;}
int instanceChildren(lua_State*L){lua_getfield(L,1,"Children");return 1;}
int instancePlayers(lua_State*L){lua_getfield(L,1,"Children");return 1;}
int instanceDestroy(lua_State*L){detachFromParent(L,1);lua_pushboolean(L,1);lua_setfield(L,1,"Destroyed");lua_pushnil(L);lua_setfield(L,1,"Parent");lua_newtable(L);lua_setfield(L,1,"Children");return 0;}
int instanceNew(lua_State*L){
 const char*c=luaL_checkstring(L,1);lua_createtable(L,0,10);lua_pushstring(L,c);lua_setfield(L,-2,"ClassName");lua_pushstring(L,c);lua_setfield(L,-2,"Name");
 lua_newtable(L);lua_setfield(L,-2,"Children");lua_pushnil(L);lua_setfield(L,-2,"Parent");pushVector(L,{});lua_setfield(L,-2,"Position");
 lua_createtable(L,0,2);pushVector(L,{});lua_setfield(L,-2,"Position");pushVector(L,{});lua_setfield(L,-2,"Rotation");lua_setfield(L,-2,"CFrame");
 lua_pushnumber(L,0);lua_setfield(L,-2,"Transparency");lua_pushboolean(L,true);lua_setfield(L,-2,"Visible");
 luaL_getmetatable(L,"MSB.Instance");lua_setmetatable(L,-2);if(lua_istable(L,2)){lua_pushstring(L,"Parent");lua_pushvalue(L,2);lua_settable(L,-3);}return 1;
}

int instanceFindClass(lua_State*L){
 const char*w=luaL_checkstring(L,2);lua_getfield(L,1,"Children");
 if(lua_istable(L,-1)){for(int i=1;i<4096;i++){lua_rawgeti(L,-1,i);if(lua_isnil(L,-1)){lua_pop(L,1);break;}lua_getfield(L,-1,"ClassName");const char*n=lua_tostring(L,-1);bool match=n&&std::string(n)==w;lua_pop(L,1);if(match)return 1;lua_pop(L,1);}}
 lua_pop(L,1);lua_pushnil(L);return 1;
}
int instanceDescendants(lua_State*L){
 lua_newtable(L);int out=lua_gettop(L);int count=0;
 // Bounded recursive traversal prevents malformed cyclic Parent/Children graphs from exhausting the VM.
 auto walk=[&](auto&& self,int node,int depth)->void{
  if(depth>64||count>=4096)return;
  lua_getfield(L,node,"Children");if(!lua_istable(L,-1)){lua_pop(L,1);return;}int children=lua_gettop(L);
  for(int i=1;i<=4096&&count<4096;i++){lua_rawgeti(L,children,i);if(lua_isnil(L,-1)){lua_pop(L,1);break;}int child=lua_gettop(L);lua_pushvalue(L,child);lua_rawseti(L,out,++count);self(self,child,depth+1);lua_pop(L,1);}
  lua_pop(L,1);
 };
 walk(walk,1,0);return 1;
}
int instanceFullName(lua_State*L){
 std::string result;lua_pushvalue(L,1);int depth=0;
 while(lua_istable(L,-1)&&depth++<64){lua_getfield(L,-1,"Name");const char*n=lua_tostring(L,-1);if(n){if(!result.empty())result="."+result;result=n+result;}lua_pop(L,1);lua_getfield(L,-1,"Parent");lua_remove(L,-2);}
 lua_pop(L,1);lua_pushlstring(L,result.data(),result.size());return 1;
}
int instanceDescendantOf(lua_State*L){
 lua_pushvalue(L,1);bool found=false;int depth=0;
 while(lua_istable(L,-1)&&depth++<128){lua_getfield(L,-1,"Parent");lua_remove(L,-2);if(lua_rawequal(L,-1,2)){found=true;break;}if(lua_isnil(L,-1))break;}
 lua_pop(L,1);lua_pushboolean(L,found);return 1;
}
int instanceClearChildren(lua_State*L){lua_getfield(L,1,"Children");if(lua_istable(L,-1)){lua_pushnil(L);lua_setfield(L,-2,"Children");lua_newtable(L);lua_setfield(L,1,"Children");}lua_pop(L,1);return 0;}
int instanceGetAttribute(lua_State*L){const char*k=luaL_checkstring(L,2);lua_getfield(L,1,"Attributes");if(lua_istable(L,-1))lua_getfield(L,-1,k);else lua_pushnil(L);return 1;}
int instanceSetAttribute(lua_State*L){const char*k=luaL_checkstring(L,2);lua_getfield(L,1,"Attributes");if(!lua_istable(L,-1)){lua_pop(L,1);lua_newtable(L);lua_pushvalue(L,-1);lua_setfield(L,1,"Attributes");}lua_pushvalue(L,3);lua_setfield(L,-2,k);return 0;}
int instanceGetAttributes(lua_State*L){lua_getfield(L,1,"Attributes");if(!lua_istable(L,-1)){lua_pop(L,1);lua_newtable(L);}return 1;}
int instanceGetPropertyChangedSignal(lua_State*L){lua_newtable(L);lua_pushstring(L,luaL_checkstring(L,2));lua_setfield(L,-2,"Name");lua_pushboolean(L,true);lua_setfield(L,-2,"Available");return 1;}
int instanceClone(lua_State*L){
 // Deep-copy plain instance data; methods/metatables are restored on every copied node.
 auto clone=[&](auto&& self,int src,int depth)->void{
  src=lua_absindex(L,src);
  if(depth>32){lua_newtable(L);return;}
  lua_newtable(L);int dst=lua_gettop(L);
  lua_pushnil(L);while(lua_next(L,src)!=0){
   const char*k=lua_tostring(L,-2);
   if(k&&std::string(k)!="Parent"&&std::string(k)!="Children"&&std::string(k)!="Destroyed"){
    
    lua_pushvalue(L,-2);lua_insert(L,-2);lua_rawset(L,dst);
   }
   lua_pop(L,1);
  }
  lua_newtable(L);int kids=lua_gettop(L);lua_getfield(L,src,"Children");if(lua_istable(L,-1)){for(int i=1;i<=512;i++){lua_rawgeti(L,-1,i);if(lua_isnil(L,-1)){lua_pop(L,1);break;}self(self,-1,depth+1);lua_rawseti(L,kids,i);lua_pop(L,1);}}lua_pop(L,1);
  lua_pushvalue(L,kids);lua_setfield(L,dst,"Children");lua_pop(L,1);luaL_getmetatable(L,"MSB.Instance");lua_setmetatable(L,dst);
 };
 clone(clone,1,0);return 1;
}
void setFn(lua_State*L,const char*n,lua_CFunction f){lua_pushcfunction(L,f,n);lua_setfield(L,-2,n);}
void setMeta(lua_State*L,const char*n,lua_CFunction idx){luaL_newmetatable(L,n);lua_pushcfunction(L,idx,"__index");lua_setfield(L,-2,"__index");lua_pop(L,1);}
}

void registerApi(lua_State*L){
 luaL_newmetatable(L,"MSB.Vector3");lua_pushcfunction(L,vectorIndex,"__index");lua_setfield(L,-2,"__index");lua_pushcfunction(L,vectorAdd,"__add");lua_setfield(L,-2,"__add");lua_pushcfunction(L,vectorSub,"__sub");lua_setfield(L,-2,"__sub");lua_pushcfunction(L,vectorMul,"__mul");lua_setfield(L,-2,"__mul");lua_pushcfunction(L,vectorDiv,"__div");lua_setfield(L,-2,"__div");lua_pushcfunction(L,vectorString,"__tostring");lua_setfield(L,-2,"__tostring");lua_pop(L,1);
 luaL_newmetatable(L,"MSB.CFrame");lua_pushcfunction(L,cframeIndex,"__index");lua_setfield(L,-2,"__index");lua_pushcfunction(L,cframeMul,"__mul");lua_setfield(L,-2,"__mul");lua_pop(L,1);
 setMeta(L,"MSB.Instance",instanceIndex);luaL_getmetatable(L,"MSB.Instance");lua_pushcfunction(L,instanceNewIndex,"__newindex");lua_setfield(L,-2,"__newindex");lua_pop(L,1);
 lua_newtable(L);setFn(L,"IsA",instanceIsA);setFn(L,"FindFirstChild",instanceFind);setFn(L,"FindFirstChildOfClass",instanceFindClass);setFn(L,"GetChildren",instanceChildren);setFn(L,"GetDescendants",instanceDescendants);setFn(L,"GetPlayers",instancePlayers);setFn(L,"GetFullName",instanceFullName);setFn(L,"IsDescendantOf",instanceDescendantOf);setFn(L,"ClearAllChildren",instanceClearChildren);setFn(L,"GetAttribute",instanceGetAttribute);setFn(L,"SetAttribute",instanceSetAttribute);setFn(L,"GetAttributes",instanceGetAttributes);setFn(L,"GetPropertyChangedSignal",instanceGetPropertyChangedSignal);setFn(L,"Clone",instanceClone);setFn(L,"Destroy",instanceDestroy);lua_setfield(L,LUA_REGISTRYINDEX,"MSB.InstanceMethods");
 lua_newtable(L);setFn(L,"new",vectorNew);pushVector(L,{});lua_setfield(L,-2,"zero");pushVector(L,{1,1,1});lua_setfield(L,-2,"one");pushVector(L,{1,0,0});lua_setfield(L,-2,"xAxis");pushVector(L,{0,1,0});lua_setfield(L,-2,"yAxis");pushVector(L,{0,0,1});lua_setfield(L,-2,"zAxis");lua_setglobal(L,"Vector3");
 lua_newtable(L);setFn(L,"new",cframeNew);setFn(L,"Angles",cframeAngles);setFn(L,"fromEulerAnglesXYZ",cframeAngles);lua_pushcfunction(L,cframeNew,"identity");lua_setfield(L,-2,"identity");lua_setglobal(L,"CFrame");
 lua_newtable(L);setFn(L,"new",colorNew);setFn(L,"fromRGB",colorRGB);lua_setglobal(L,"Color3");
 lua_newtable(L);setFn(L,"new",instanceNew);lua_setglobal(L,"Instance");
 lua_newtable(L);lua_pushstring(L,"Workspace");lua_setfield(L,-2,"Name");lua_pushstring(L,"Workspace");lua_setfield(L,-2,"ClassName");lua_newtable(L);lua_setfield(L,-2,"Children");luaL_getmetatable(L,"MSB.Instance");lua_setmetatable(L,-2);lua_pushvalue(L,-1);lua_setglobal(L,"workspace");lua_setglobal(L,"Workspace");
 lua_newtable(L);lua_pushstring(L,"Players");lua_setfield(L,-2,"Name");lua_pushstring(L,"Players");lua_setfield(L,-2,"ClassName");lua_newtable(L);lua_setfield(L,-2,"Children");luaL_getmetatable(L,"MSB.Instance");lua_setmetatable(L,-2);lua_setglobal(L,"Players");
 lua_newtable(L);int game=lua_gettop(L);lua_newtable(L);lua_setfield(L,game,"Services");
 lua_pushcfunction(L,[](lua_State*S)->int{
  const char*n=luaL_checkstring(S,2);std::string name(n);
  if(name=="Workspace"){lua_getglobal(S,"workspace");return 1;}
  if(name=="Players"){lua_getglobal(S,"Players");return 1;}
  lua_getfield(S,1,"Services");lua_getfield(S,-1,n);if(!lua_isnil(S,-1))return 1;lua_pop(S,1);
  lua_newtable(S);int service=lua_gettop(S);lua_pushstring(S,n);lua_setfield(S,service,"Name");lua_pushstring(S,n);lua_setfield(S,service,"ClassName");lua_newtable(S);lua_setfield(S,service,"Children");luaL_getmetatable(S,"MSB.Instance");lua_setmetatable(S,service);
  lua_pushvalue(S,service);lua_setfield(S,-3,n);return 1;
 },"GetService");lua_setfield(L,game,"GetService");
 lua_getglobal(L,"workspace");lua_setfield(L,game,"Workspace");lua_getglobal(L,"Players");lua_setfield(L,game,"Players");
 lua_pushvalue(L,game);lua_setglobal(L,"game");lua_pop(L,1);
}
void updateLocalPlayer(lua_State*L,const char*name,float x,float y,float z,float yaw,float pitch){
 lua_getglobal(L,"Players");if(!lua_istable(L,-1)){lua_pop(L,1);return;}lua_getfield(L,-1,"LocalPlayer");
 if(lua_isnil(L,-1)){lua_pop(L,1);lua_getglobal(L,"Instance");lua_getfield(L,-1,"new");lua_remove(L,-2);lua_pushstring(L,"Player");if(lua_pcall(L,1,1,0)!=0){lua_pop(L,2);return;}lua_pushvalue(L,-1);lua_setfield(L,-3,"LocalPlayer");}
 lua_pushstring(L,name?name:"LocalPlayer");lua_setfield(L,-2,"Name");pushVector(L,{x,y,z});lua_setfield(L,-2,"Position");
 lua_createtable(L,0,2);pushVector(L,{x,y,z});lua_setfield(L,-2,"Position");pushVector(L,{pitch,yaw,0});lua_setfield(L,-2,"Rotation");lua_setfield(L,-2,"CFrame");lua_pop(L,2);
}

void updateWorldEntities(lua_State*L,const std::vector<EntityData>& entities){
 const int base=lua_gettop(L);
 lua_getglobal(L,"workspace");if(!lua_istable(L,-1)){lua_settop(L,base);return;}const int ws=base+1;
 lua_newtable(L);const int children=base+2;
 lua_getglobal(L,"Players");if(!lua_istable(L,-1)){lua_settop(L,base);return;}const int players=base+3;
 lua_newtable(L);const int playerChildren=base+4;
 int childIndex=1,playerIndex=1;
 for(const auto&e:entities){
  lua_createtable(L,0,10);const int obj=lua_gettop(L);
  lua_pushstring(L,e.player?"Player":"Model");lua_setfield(L,obj,"ClassName");
  lua_pushlstring(L,e.name.data(),e.name.size());lua_setfield(L,obj,"Name");
  lua_pushboolean(L,e.player);lua_setfield(L,obj,"IsPlayer");
  pushVector(L,{e.x,e.y,e.z});lua_setfield(L,obj,"Position");
  lua_createtable(L,0,2);pushVector(L,{e.x,e.y,e.z});lua_setfield(L,-2,"Position");pushVector(L,{e.pitch,e.yaw,0});lua_setfield(L,-2,"Rotation");lua_setfield(L,obj,"CFrame");
  lua_pushvalue(L,ws);lua_setfield(L,obj,"Parent");
  luaL_getmetatable(L,"MSB.Instance");lua_setmetatable(L,obj);
  lua_pushvalue(L,obj);lua_rawseti(L,children,childIndex++);
  if(e.player){lua_pushvalue(L,obj);lua_rawseti(L,playerChildren,playerIndex++);}
  lua_pop(L,1);
 }
 lua_pushvalue(L,children);lua_setfield(L,ws,"Children");
 lua_pushvalue(L,playerChildren);lua_setfield(L,players,"Children");
 lua_settop(L,base);
}

}
