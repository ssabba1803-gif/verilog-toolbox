#include "backend/PreviewTableModel.h"
#include "parser/RangeUtil.h"
#include "types/Access.h"
#include "types/AddressConstants.h"

namespace {

QString resetDisplay(const apb::AddressRow& row) {
  if (!row.resetText.trimmed().isEmpty()) { return row.resetText.trimmed(); }
  int decValue = 0;
  const bool decOk =
      apb::parseIntStrict(row.initialText, apb::kMaxInitial, decValue) ==
      apb::IntStatus::Ok;
  return decOk ? apb::formatHex2(decValue) : QStringLiteral("—");
}

apb::Access rowAccess(const apb::AddressRow& row) {
  if (row.hasAccess) { return row.access; }
  const QString ro = row.readOnlyText.trimmed();
  return ro == QLatin1String("O") ? apb::Access::RO : apb::Access::RW;
}

}  // namespace

PreviewTableModel::PreviewTableModel(QObject* parent)
    : QAbstractListModel(parent) {}

int PreviewTableModel::rowCount(const QModelIndex& parent) const {
  return parent.isValid() ? 0 : static_cast<int>(items_.size());
}

QVariant PreviewTableModel::data(const QModelIndex& index, int role) const {
  if (!index.isValid()) { return {}; }
  const int row = index.row();
  if (row < 0 || row >= static_cast<int>(items_.size())) { return {}; }
  const Item& item = items_.at(row);
  if (role == AddressRole) { return item.address; }
  if (role == BitSignalRole) { return item.bitSignal; }
  if (role == DecRole) { return item.dec; }
  if (role == HexRole) { return item.hex; }
  if (role == ReadOnlyRole) { return item.readOnly; }
  if (role == AccessRole) { return item.access; }
  if (role == AccessHelpRole) { return item.accessHelp; }
  if (role == ResetRole) { return item.reset; }
  return {};
}

QHash<int, QByteArray> PreviewTableModel::roleNames() const {
  return {{AddressRole, "address"},
          {BitSignalRole, "bitSignal"},
          {DecRole, "dec"},
          {HexRole, "hex"},
          {ReadOnlyRole, "readOnly"},
          {AccessRole, "access"},
          {AccessHelpRole, "accessHelp"},
          {ResetRole, "reset"}};
}

void PreviewTableModel::setRows(const QVector<apb::AddressRow>& rows) {
  beginResetModel();
  items_.clear();
  for (const apb::AddressRow& row : rows) {
    if (!row.used) { continue; }
    Item item;
    item.address = row.addressValid ? QString::number(row.address)
                                    : row.addressText;
    item.bitSignal = row.bitSignal;
    item.dec = row.initialText;
    item.hex = resetDisplay(row);
    item.readOnly = row.readOnlyText;
    const apb::Access acc = rowAccess(row);
    item.access = row.accessText.isEmpty()
        ? QString::fromLatin1(apb::accessName(acc))
        : row.accessText.toUpper();
    item.accessHelp = row.hasAccess || row.accessText.isEmpty()
        ? apb::accessHelp(acc) : QStringLiteral("허용되지 않는 값");
    item.reset = resetDisplay(row);
    items_.append(item);
  }
  endResetModel();
}

int PreviewTableModel::count() const {
  return static_cast<int>(items_.size());
}
