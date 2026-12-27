#pragma once
#include <QByteArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>
#include <QString>
#include <QVector>
#include "WorkspaceGuard.h"
#include "WorkspaceInstances.h"

namespace toolbox {

// 여러 도구의 작업 상태를 .json 한 파일로 저장·복원하기 위한 값 묶음.
struct WorkspaceState {
  int version = 1;
  QString topFolder;
  QString topName = QStringLiteral("top");
  QString apbExcelPath;
  QString apbModuleName = QStringLiteral("apb_reg_map");
  bool apbSimEnabled = false;  // 시뮬레이션 검증 토글의 기본값은 OFF
  QString vpeInputPath;
  QVector<TopInstanceEntry> topInstances;  // Top Builder 인스턴스 설정
};

inline QByteArray workspaceToJson(const WorkspaceState& s) {
  QJsonObject top;
  top.insert("folderPath", s.topFolder);
  top.insert("topName", s.topName);
  top.insert("instances", topInstancesToJson(s.topInstances));
  QJsonObject apb;
  apb.insert("excelPath", s.apbExcelPath);
  apb.insert("moduleName", s.apbModuleName);
  apb.insert("simEnabled", s.apbSimEnabled);
  QJsonObject vpe;
  vpe.insert("inputPath", s.vpeInputPath);
  QJsonObject root;
  root.insert("version", s.version);
  root.insert("topBuilder", top);
  root.insert("apbReg", apb);
  root.insert("portExtractor", vpe);
  return QJsonDocument(root).toJson(QJsonDocument::Indented);
}

inline bool workspaceFromJson(const QByteArray& data, WorkspaceState& out,
                              QString& error) {
  error.clear();
  if (data.size() > kMaxWorkspaceBytes) {
    error = QStringLiteral("작업 파일이 너무 큽니다(최대 64KB).");
    return false;
  }
  QJsonParseError pe;
  const QJsonDocument doc = QJsonDocument::fromJson(data, &pe);
  if (pe.error != QJsonParseError::NoError) {
    error = QString("작업 파일 JSON을 읽을 수 없습니다(오프셋 %1): %2")
                .arg(pe.offset)
                .arg(pe.errorString());
    return false;
  }
  if (!doc.isObject()) {
    error = "작업 파일 형식이 올바르지 않습니다(JSON 객체가 아님).";
    return false;
  }
  const QJsonObject root = doc.object();
  if (!checkWorkspaceVersion(root, error)) { return false; }
  WorkspaceState s;
  const QJsonObject top = root.value("topBuilder").toObject();
  const QJsonObject apb = root.value("apbReg").toObject();
  const QJsonObject vpe = root.value("portExtractor").toObject();
  const QString topName = top.value("topName").toString();
  if (!topName.isEmpty()) { s.topName = topName; }
  const QString mod = apb.value("moduleName").toString();
  if (!mod.isEmpty()) { s.apbModuleName = mod; }
  s.topFolder = top.value("folderPath").toString();
  s.apbExcelPath = apb.value("excelPath").toString();
  s.apbSimEnabled = apb.value("simEnabled").toBool(false);
  s.vpeInputPath = vpe.value("inputPath").toString();
  const bool safe = workspaceFieldsSafe(s.topFolder, s.topName,
                                        s.apbExcelPath, s.apbModuleName,
                                        s.vpeInputPath, error);
  if (!safe) { return false; }
  if (!topInstancesFromJson(top.value("instances"), s.topInstances, error)) {
    return false;
  }
  out = s;
  return true;
}

}  // namespace toolbox
