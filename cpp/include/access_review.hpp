#pragma once
#include <cstdint>
namespace access_review {
enum Decision { DENY, APPROVE };
struct Record { std::uint32_t subject, resource, expires_at; bool active, reviewer_approved; };
inline bool valid(const Record& r) { return r.subject!=0 && r.resource!=0 && r.expires_at!=0; }
inline Decision evaluate(const Record& r,std::uint32_t now,bool clock_valid) {
  if(!clock_valid || !valid(r) || !r.active || !r.reviewer_approved) return DENY;
  // Expiry comparison assumes records and now share a monotonic epoch and are within half-range.
  const std::uint32_t age=now-r.expires_at;
  if(age == 0x80000000u) return DENY; // ambiguous half-range ordering is never approved
  return age > 0x80000000u ? APPROVE : DENY;
}
}
