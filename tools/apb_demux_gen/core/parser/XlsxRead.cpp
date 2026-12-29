#include "parser/XlsxRead.h"
#include <QFileInfo>
#include "parser/XlsxInternal.h"
#ifdef ADG_HAS_OPENXLSX
#include <OpenXLSX.hpp>
#include <exception>

namespace apb_demux {
namespace {

bool readOpenXlsx(const QString& path, const QString& file, RawSheet& out) {
  OpenXLSX::XLDocument doc;
  doc.open(path.toUtf8().toStdString());
  const bool ok = xldetail::findAndRead(doc, file, out);
  doc.close();
  return ok;
}

}  // namespace

bool readExcelRows(const QString& path, RawSheet& out) {
  out = RawSheet();
  const QString file = QFileInfo(path).fileName();
  if (!QFileInfo::exists(path)) {
    out.hasFileIssue = true;
    out.fileIssue = xldetail::makeFileIssue(file,
        QStringLiteral("파일을 찾을 수 없습니다(이동/삭제됨)."),
        QStringLiteral("파일 경로를 확인하고 다시 열어 주세요."),
        toolbox::ErrorTarget::Environment);
    out.fileIssue.message = QStringLiteral("파일을 찾을 수 없습니다");
    return false;
  }
  try {
    return readOpenXlsx(path, file, out);
  } catch (const std::exception&) {
    out.hasFileIssue = true;
    out.fileIssue = xldetail::makeFileIssue(file,
        QStringLiteral("Excel 파일을 열지 못했습니다. 깨졌거나 Excel 형식이 "
                       "아닙니다."),
        QStringLiteral("Excel에서 파일을 다시 저장한 뒤 열어 주세요."),
        toolbox::ErrorTarget::ExcelFile);
    return false;
  }
}

}  // namespace apb_demux
#else
namespace apb_demux {
bool readExcelRows(const QString&, RawSheet& out) {
  out = RawSheet();
  out.hasFileIssue = true;
  out.fileIssue.file = QStringLiteral("Excel");
  out.fileIssue.message = QStringLiteral("Excel을 읽는 기능이 없는 빌드입니다.");
  out.fileIssue.cause = out.fileIssue.message;
  out.fileIssue.action = QStringLiteral("정식 배포본으로 다시 설치하세요.");
  out.fileIssue.target = toolbox::ErrorTarget::Environment;
  return false;
}
}  // namespace apb_demux
#endif
