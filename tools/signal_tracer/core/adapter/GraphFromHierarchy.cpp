#include "adapter/GraphFromHierarchy.h"
#include <algorithm>

namespace sig {
namespace {

PortDir toDir(const std::string& d) {
  if (d == "Output") { return PortDir::Output; }
  if (d == "Inout") { return PortDir::Inout; }
  return PortDir::Input;
}

void addInstances(const hv::HierarchyResult& r, DesignGraph& g) {
  for (const hv::HierarchyNode& n : r.nodes) {
    InstanceNode in;
    in.path = n.fullPath;
    in.module = n.moduleName;
    in.file = n.sourceFile;
    in.line = n.sourceLine;
    in.isTop = n.depth == 0;
    g.instances.push_back(in);
  }
}

void addNets(const hv::HierarchyResult& r, DesignGraph& g) {
  for (const hv::ConnNet& n : r.connect.nets) {
    NetInfo info;
    info.name = n.name;
    info.width = n.width;
    info.kind = n.kind;
    info.file = n.file;
    info.line = n.line;
    g.nets.push_back(info);
  }
}

void addEndpoints(const hv::HierarchyResult& r, DesignGraph& g) {
  for (const hv::ConnPort& p : r.connect.ports) {
    PortEndpoint ep;
    ep.instance = p.instance;
    ep.module = p.module;
    ep.file = p.file;
    ep.line = p.line;
    ep.port = p.port;
    ep.slice = p.slice;
    ep.direction = toDir(p.direction);
    ep.topNet = p.net;
    g.endpoints.push_back(ep);
  }
}

void addAliases(const hv::HierarchyResult& r, DesignGraph& g) {
  for (const hv::ConnAlias& a : r.connect.aliases) {
    NetAlias al;
    al.fromNet = a.fromNet;
    al.toNet = a.toNet;
    al.kind = a.kind;
    al.file = a.file;
    al.line = a.line;
    g.aliases.push_back(al);
  }
}

}  // namespace

DesignGraph graphFromHierarchy(const hv::HierarchyResult& r) {
  DesignGraph g;
  g.topName = r.connect.topName.empty() ? r.selectedTop : r.connect.topName;
  addInstances(r, g);
  addNets(r, g);
  addEndpoints(r, g);
  addAliases(r, g);
  return g;
}

std::vector<std::string> listSignalNames(const DesignGraph& g) {
  std::vector<std::string> names;
  names.reserve(g.nets.size());
  for (const NetInfo& n : g.nets) { names.push_back(n.name); }
  std::sort(names.begin(), names.end());
  names.erase(std::unique(names.begin(), names.end()), names.end());
  return names;
}

}  // namespace sig
