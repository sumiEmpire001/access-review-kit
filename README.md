# Access Review Kit

A portable C++11 access-review decision core with default-deny evaluation.

## Decision rules

An access record is approved only when the subject and resource identifiers are nonzero, the record is active, a reviewer has approved it, the clock is declared valid, and the supplied time is before the record's expiry. Expired, malformed, inactive, unreviewed, or clock-invalid records are denied.

## Build and test

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Integration and limitations

This library is an in-memory decision primitive, not an identity provider or policy engine. The caller must authenticate reviewers, authorize changes, persist audit events, protect identifiers, and supply a monotonic time source in a consistent epoch. The expiry comparison uses 32-bit modular ordering and assumes observations remain within half the counter range. It does not perform network access or modify permissions on an operating system or cloud account.
