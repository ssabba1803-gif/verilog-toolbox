#pragma once
#include <string>
#include <vector>
#include "../types/ModuleInfo.h"

namespace vpe {
struct PortsRow {
  std::string direction;
  std::string bitDepth;
  std::string name;
  std::string topNetName;
  std::string topType;
  std::string connectedTo;
  std::string checkNote;
  std::string useFpga;
};

struct DetailsRow {
  std::string moduleName;
  std::string sourceFile;
  std::string sourceLine;
  std::string direction;
  std::string bitDepth;
  std::string signalName;
  std::string declaration;
  std::string range;
  std::string array;
  std::string dataType;
  std::string parseStatus;
  std::string warning;
  std::string comment;
};

std::string bitDepthText(const PortInfo& p);
bool isNumericText(const std::string& s);
bool parseDoubleStrict(const std::string& s, double& out);
std::vector<PortsRow> buildPortsRows(const ModuleInfo& m);
// Top 연동으로 채워진 열(Top Net Name · Top Type)이 하나라도 있는가.
bool hasTopLinkColumns(const std::vector<PortsRow>& rows);
// Top 로직 연결 점검 문장이 하나라도 있는가.
bool hasCheckNotes(const std::vector<PortsRow>& rows);
std::vector<DetailsRow> buildDetailsRows(
    const std::vector<ModuleInfo>& modules);
}  // namespace vpe
