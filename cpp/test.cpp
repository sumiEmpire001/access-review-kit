#include "access_review.hpp"
#include <cassert>
int main() {
  using namespace access_review;
  Record r={7,11,500,true,true};
  assert(evaluate(r,499,true)==APPROVE);
  assert(evaluate(r,500,true)==DENY);
  assert(evaluate(r,501,true)==DENY);
  assert(evaluate(r,499,false)==DENY);
  assert(evaluate(r,500u+0x80000000u,true)==DENY);
  r.active=false; assert(evaluate(r,499,true)==DENY);
  r.active=true; r.reviewer_approved=false; assert(evaluate(r,499,true)==DENY);
  r.reviewer_approved=true; r.subject=0; assert(evaluate(r,499,true)==DENY);
  return 0;
}
