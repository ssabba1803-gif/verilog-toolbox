#include "SignalQuery.h"

namespace sig {

SignalQuery parseSignalQuery(const std::string& text) {
  SignalQuery q;
  std::string s = trimText(text);
  if (s.empty()) { return q; }
  size_t lb = s.find('[');
  if (lb == std::string::npos) {
    q.name = s;
    q.ok = true;
    return q;
  }
  q.name = trimText(s.substr(0, lb));
  SliceRange r = parseSlice(s.substr(lb));
  if (q.name.empty() || !r.present) { return SignalQuery{}; }
  q.slice = r;
  q.ok = true;
  return q;
}

std::string displaySignal(const SignalQuery& q) {
  if (!q.slice.present) { return q.name; }
  return q.name + " " + q.slice.text();
}

}  // namespace sig
