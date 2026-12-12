import time
from collections import defaultdict
from pathlib import Path



_results = defaultdict(lambda: {
  "passed": 0,
  "failed": 0,
  "skipped": 0,
  "duration": 0.0,
  "failures": []
})

_start_time = None



def pytest_sessionstart(session):
  global _start_time

  _start_time = time.perf_counter()



def pytest_runtest_logreport(report):
  if report.when != "call":
    return

  filename = Path(report.location[0]).name
  result = _results[filename]

  result["duration"] += report.duration

  if report.passed:
    result["passed"] += 1

  elif report.failed:
    result["failed"] += 1

    crash = getattr(report.longrepr, "reprcrash", None)

    result["failures"].append({
      "line": report.location[1] + 1,
      "name": report.location[2],
      "message": crash.message if crash else "Unknown failure",
    })

  elif report.skipped:
    result["skipped"] += 1



def format_failure(filename, failure):
  print(f"\n\033[31m[FAIL]\033[0m {filename}:{failure['line']}")
  print(f"       Test:      {failure['name']}")

  exception = failure["message"].split(":", 1)[0]

  print(f"       Exception: {exception.strip()}")



def pytest_sessionfinish(session, exitstatus):
  elapsed = time.perf_counter() - _start_time

  total = sum(
    r["passed"] + r["failed"] + r["skipped"]
    for r in _results.values()
  )

  passed = sum(r["passed"] for r in _results.values())
  failed = sum(r["failed"] for r in _results.values())
  skipped = sum(r["skipped"] for r in _results.values())

  # Individual test file results and failures
  for filename, result in sorted(_results.items()):

    # Print individual failures first
    for failure in result["failures"]:
      format_failure(filename, failure)
      print()

    # Print file summary afterward
    if result["failed"] == 0:
      status = "\033[32m[PASS]\033[0m"
    else:
      status = "\033[31m[FAIL]\033[0m"

    print(
      f"{status} {filename:<29} | "
      f"({result['duration'] * 1000:.2f} ms)"
    )

  # Test summary
  print("-" * 50)

  print(
    f"\033[33m[SUMMARY]\033[0m {passed}/{total} tests passed, "
    f"{failed} failed, {skipped} skipped"
  )

  print(f"\033[33m[TIME]\033[0m    {elapsed:.2f} seconds")

  print("-" * 50)

  # Final status
  if exitstatus == 0:
    print("\n\033[32m[SUCCESS]\033[0m All Python tests passed.\n")
  else:
    print("\n\033[31m[ERROR]\033[0m Python test suite failed.\n")



def pytest_report_teststatus(report, config):
  if report.when == "call":
    return report.outcome, "", ""
