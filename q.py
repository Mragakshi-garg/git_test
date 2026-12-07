import sys
def parse_time(s):
    h, m = map(int, s.split(":"))
    return h * 60 + m
def format_time(minutes):
    return f"{minutes // 60:02d}:{minutes % 60:02d}"


def find_free_slots(work1, busy1, work2, busy2, k):

    start = max(parse_time(work1[0]), parse_time(work2[0]))
    end = min(parse_time(work1[1]), parse_time(work2[1]))

    if start >= end:
        return []

    intervals = []

    for s, e in busy1 + busy2:
        s = max(parse_time(s), start)
        e = min(parse_time(e), end)

        if s < e:
            intervals.append((s, e))

    # Sort by start time
    intervals.sort()

    # Merge overlapping intervals
    merged = []

    for s, e in intervals:
        if not merged or s > merged[-1][1]:
            merged.append([s, e])
        else:
            merged[-1][1] = max(merged[-1][1], e)

    # Find free slots
    result = []
    current = start

    for s, e in merged:

        # Free time before this busy interval
        if s - current >= k:
            result.append(
                f"{format_time(current)}-{format_time(s)}"
            )

        current = max(current, e)

    # Free time after last busy interval
    if end - current >= k:
        result.append(
            f"{format_time(current)}-{format_time(end)}"
        )

    return result


# =========================
# INPUT
# =========================

input = sys.stdin.readline

# Person 1 working hours
work1 = input().split()

# Person 1 busy count
n1 = int(input())

busy1 = []
for _ in range(n1):
    busy1.append(input().split())

# Person 2 working hours
work2 = input().split()

# Person 2 busy count
n2 = int(input())

busy2 = []
for _ in range(n2):
    busy2.append(input().split())

# Minimum meeting duration
k = int(input())


# =========================
# SOLVE
# =========================

answer = find_free_slots(work1, busy1, work2, busy2, k)

if answer:
    for slot in answer:
        print(slot)
else:
    print("NONE")