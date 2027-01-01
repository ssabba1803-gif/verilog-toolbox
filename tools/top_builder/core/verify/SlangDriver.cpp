#include "verify/ActualExtract.h"
#include "verify/SlangShared.h"
#include "io/XlsxPathInternal.h"

#ifdef TOP_VERIFY_HAS_SLANG
#include <exception>
#include <string>
#include <slang/ast/Compilation.h>
#include <slang/ast/symbols/InstanceSymbols.h>
#include <slang/diagnostics/DiagnosticEngine.h>
#include <slang/driver/Driver.h>
#include <slang/text/SourceManager.h>

namespace top::verify {
namespace drvdetail {

// slang의 SourceLoader는 좁은 경로 문자열을 Windows ANSI 코드페이지의
// fs::path로 해석한다. ASCII면 그대로, 비ASCII면 8.3 ASCII 짧은 경로,
// 그것도 없으면 ANSI 바이트로 넘긴다.
std::string slangArg(const QString& path) {
#ifdef _WIN32
  if (pathdetail::isAsciiText(path)) { return path.toStdString(); }
  const QString shortPath = pathdetail::shortAsciiPath(path);
  if (!shortPath.isEmpty()) { return shortPath.toStdString(); }
  return path.toLocal8Bit().toStdString();
#else
  return path.toStdString();
#endif
}

void collectErrors(slang::ast::Compilation& comp,
                   const slang::SourceManager& sm, RawTop& raw) {
  slang::DiagnosticEngine engine(sm);
  int count = 0;
  for (const slang::Diagnostic& d : comp.getAllDiagnostics()) {
    if (!d.isError()) { continue; }
    ++count;
    if (raw.diagnostics.size() < 3) {
      raw.diagnostics.append(
          QString::fromStdString(engine.formatMessage(d)));
    }
  }
  if (count > 0) {
    raw.fatalError = QString("Verilog 문법 오류 %1건: %2")
        .arg(count)
        .arg(raw.diagnostics.join(" / "));
  }
}

}  // namespace drvdetail

RawTop runSlangFiles(const QStringList& files, const QString& topName) {
  RawTop raw;
  slang::driver::Driver driver;
  driver.addStandardArgs();
  driver.languageVersion = slang::LanguageVersion::v1800_2017;
  for (const QString& f : files) {
    driver.sourceLoader.addFiles(drvdetail::slangArg(f));
  }
  try {
    if (!driver.parseAllSources()) {
      raw.fatalError = "Verilog 소스 파일을 읽지 못했습니다.";
      return raw;
    }
    auto comp = driver.createCompilation();
    if (comp == nullptr) {
      raw.fatalError = "Verilog 문법 분석을 시작하지 못했습니다.";
      return raw;
    }
    const slang::SourceManager& sm = *comp->getSourceManager();
    drvdetail::collectErrors(*comp, sm, raw);
    if (!raw.fatalError.isEmpty()) { return raw; }
    const std::string wanted = topName.toStdString();
    for (const slang::ast::InstanceSymbol* root :
         comp->getRoot().topInstances) {
      if (std::string(root->getDefinition().name) != wanted) { continue; }
      slangdetail::collectFromTop(*root, sm, raw);
      raw.ok = true;
      break;
    }
    if (!raw.ok) {
      raw.fatalError = "top 모듈 '" + topName + "'을 찾지 못했습니다.";
    }
  } catch (const std::exception&) {
    raw.fatalError = "Verilog 분석 중 예상치 못한 오류가 발생했습니다.";
  }
  return raw;
}

bool slangAvailable() { return true; }
}  // namespace top::verify
#else
namespace top::verify {
RawTop runSlangFiles(const QStringList& files, const QString& topName) {
  (void)files;
  (void)topName;
  RawTop raw;
  raw.fatalError =
      "Verilog 문법 분석 엔진이 포함되지 않은 빌드입니다.";
  return raw;
}

bool slangAvailable() { return false; }
}  // namespace top::verify
#endif
