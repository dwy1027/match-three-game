#include <array>
#include <set>
#include <cassert>
#include <iostream>
using Grid=std::array<std::array<int,5>,5>;
std::set<std::pair<int,int>> matches(const Grid& g){std::set<std::pair<int,int>> s;for(int r=0;r<5;r++)for(int c=0;c<5;c++){if(c<3&&g[r][c]==g[r][c+1]&&g[r][c]==g[r][c+2])for(int k=0;k<3;k++)s.insert({r,c+k});if(r<3&&g[r][c]==g[r+1][c]&&g[r][c]==g[r+2][c])for(int k=0;k<3;k++)s.insert({r+k,c});}return s;}
int main(){Grid g{};for(int r=0;r<5;r++)for(int c=0;c<5;c++)g[r][c]=(r+c)%5;assert(matches(g).empty());g[0][0]=g[0][1]=g[0][2]=9;assert(matches(g).size()==3);std::cout<<"Match detection tests passed\n";}
