a=open('input').read().replace('\n', '')
candidates = range(1, len(a) + 1)
work = 0
for i in range(len(a)):
    for c in candidates:
        work += (len(a) - i) // c
    candidates = [c for c in candidates if len(set(a[i::c]) - set('?')) <= 1]
    if candidates[0] * i > len(a):
        break
print(candidates[0])
