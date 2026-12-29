#pragma once
#include "verify/ActualExtract.h"

#ifdef TOP_VERIFY_HAS_SLANG
namespace slang {
class SourceManager;
}
namespace slang::ast {
class Expression;
class InstanceSymbol;
class ContinuousAssignSymbol;
class PortSymbol;
class PortConnection;
class Symbol;
}

namespace top::verify::slangdetail {

bool expandExprBits(const slang::ast::Expression& e, QVector<ConnBit>& out);
bool expandSelectExpr(const slang::ast::Expression& e,
                      QVector<ConnBit>& out);
QString constNormOf(const slang::ast::Expression& e, bool& ok);
bool constIntOf(const slang::ast::Expression& e, int& out);
void pushNetBit(QVector<ConnBit>& out, const QString& path, int bit);
bool appendConstBits(const QString& norm, int width, QVector<ConnBit>& out);
bool appendWhole(const slang::ast::Expression& e,
                 const slang::ast::Symbol& sym, QVector<ConnBit>& out);
void resolveBits(QVector<ConnBit>& bits, bool isInput, const AssignMaps& maps);
QString relName(const QString& path, const QString& rootPath);

void collectAssign(const slang::ast::ContinuousAssignSymbol& ca,
                   AssignMaps& maps);
void collectPort(const slang::ast::PortSymbol& port,
                 const slang::ast::PortConnection* pc,
                 const slang::SourceManager& sm, const QString& rootPath,
                 const AssignMaps& maps, ActualPort& out);
void collectFromTop(const slang::ast::InstanceSymbol& root,
                    const slang::SourceManager& sm, RawTop& raw);

}  // namespace top::verify::slangdetail
#endif
