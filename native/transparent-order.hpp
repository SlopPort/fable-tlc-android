#pragma once
#include "coordinates.hpp"
#include <algorithm>
#include <cstdint>
#include <vector>

namespace slopport {
struct TransparentSource {
 const std::vector<float>* positions;
 const std::vector<uint16_t>* indices;
 coordinates::Mat4 modelView;
};
struct TransparentRun{size_t source,first,count;};
struct TransparentQueue{
 std::vector<std::vector<uint16_t>> indices;
 std::vector<TransparentRun> runs;
};
// RH eye coordinates look down -Z. Centroid ordering is an approximation for
// nonintersecting triangles; clipping and intersecting surfaces need more work.
inline TransparentQueue transparentQueue(const std::vector<TransparentSource>& sources){
 if(sources.size()>4096)throw std::runtime_error("Transparent source count limit");
 struct Triangle{double depth;size_t source,offset;};std::vector<Triangle> triangles;
 TransparentQueue result;result.indices.resize(sources.size());size_t total=0;
 for(size_t source=0;source<sources.size();++source){const auto& input=sources[source];
  if(!input.positions||!input.indices)throw std::runtime_error("Missing transparent source");
  const auto& positions=*input.positions;const auto& indices=*input.indices;coordinates::finite(input.modelView);
  if(positions.size()%3||indices.size()%3)throw std::runtime_error("Transparent geometry shape mismatch");
  total+=indices.size()/3;if(total>1024*1024)throw std::runtime_error("Transparent triangle count limit");
  result.indices[source].reserve(indices.size());
  for(size_t i=0;i<indices.size();i+=3){double depth=0;
   for(unsigned k=0;k<3;++k){size_t v=size_t(indices[i+k])*3;if(v+2>=positions.size())throw std::runtime_error("Transparent index outside vertices");
    coordinates::Vec3 point{positions[v],positions[v+1],positions[v+2]};depth+=coordinates::apply(input.modelView,point)[2];}
   triangles.push_back({depth,source,i});
  }
 }
 std::stable_sort(triangles.begin(),triangles.end(),[](const Triangle& a,const Triangle& b){return a.depth<b.depth;});
 for(auto t:triangles){auto& out=result.indices[t.source];size_t first=out.size();const auto& original=*sources[t.source].indices;
  for(unsigned k=0;k<3;++k)out.push_back(original[t.offset+k]);
  if(!result.runs.empty()&&result.runs.back().source==t.source)result.runs.back().count+=3;
  else result.runs.push_back({t.source,first,3});
 }return result;
}
inline std::vector<uint16_t> transparentOrder(const std::vector<float>& positions,
 const std::vector<uint16_t>& indices,const coordinates::Mat4& modelView){
 auto queue=transparentQueue({{&positions,&indices,modelView}});return std::move(queue.indices[0]);
}
}
