#include "parser/VerilogReaderInternal.h"
#include <QFile>
#include <QFileInfo>
#include "parser/VerilogHeader.h"

namespace bypass {
namespace vdetail {

bool fillHeader(const QString& path, Design& design,
                QVector<SourceError>& errors) {
  const QString fileName = QFileInfo(path).fileName();
  QFile file(path);
  if (!file.open(QIODevice::ReadOnly)) {
    SourceError e;
    e.file = fileName;
    e.cause = "Verilog 파일을 읽지 못했습니다: " + file.errorString();
    e.action = "파일 권한과 다른 프로그램이 잠근 상태인지 확인하세요.";
    e.target = toolbox::ErrorTarget::Environment;
    errors.append(e);
    return false;
  }
  const QString source = QString::fromUtf8(file.readAll());
  file.close();
  QString paramText, portText, headerErr;
  if (!extractVerilogHeader(source, design.moduleName, design.ports,
                            paramText, portText, headerErr)) {
    SourceError e;
    e.file = fileName;
    e.cause = headerErr;
    e.action = "모듈 헤더를 표준 Verilog 형식으로 다시 저장한 뒤 여세요.";
    e.target = toolbox::ErrorTarget::VerilogCode;
    errors.append(e);
    return false;
  }
  design.rawHeader = true;
  design.paramText = paramText;
  design.portText = portText;
  design.paramValues = parseParamDefaults(paramText);
  return true;
}

}  // namespace vdetail
}  // namespace bypass
