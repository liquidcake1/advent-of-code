import sys
import os
import re
lines = open(sys.argv[1], 'r').read().strip().split("\n")
line_re = re.compile(r"^acc = (?:(-?\d+) - )?acc(?: \+ (-?\d+))?(?: if acc ([<>]) (-?\d+))?$")
def parse(line):
    match = line_re.match(line)
    ret = {}
    ret["sub_from"] = int(match.group(1)) if match.group(1) else None
    ret["add"] = int(match.group(2)) if match.group(2) else 0
    ret["ineq"] = (match.group(3), int(match.group(4))) if match.group(3) else None
    return ret
prog = list(map(parse, lines))
def run(prog, acc):
    for instruction in prog:
        if instruction["ineq"] is not None:
            ineq, thresh = instruction["ineq"]
            if ineq == "<" and acc >= thresh:
                continue
            if ineq == ">" and acc <= thresh:
                continue
        if instruction["sub_from"]:
            acc = instruction["sub_from"] - acc
        acc += instruction["add"]
    return acc

print("Part 1: ", run(prog, 2026))

class range:
    __slots__ = ['start', 'end']
    def __init__(self, start, end):
        self.start = start
        self.end = end

    def add(self, i):
        return self.__class__(self.start + i, self.end + i)

    def sub_from(self, i):
        return self.__class__(i - self.end, i - self.start)

    def below_only_inclusive(self, i):
        if i < self.start:
            return None
        return range(self.start, min(i, self.end))

    def above_only_inclusive(self, i):
        if i > self.end:
            return None
        return range(max(i, self.start), self.end)

    def has(self, i):
        return self.start <= i <= self.end

    def merge(self, other):
        # if disjoint, return self
        # if inside, return None
        # if not, return merge
        if self.end < other.start - 1:
            return self
        if self.start > other.end + 1:
            return self
        if self.start >= other.start and self.end <= other.end:
            return None
        return self.__class__(min(self.start, other.start), max(self.end, other.end))

    def __hash__(self):
        return hash((self.start, self.end))

    def __eq__(self, other):
        return self.start == other.start and self.end == other.end

    def __repr__(self):
        return f"{self.__class__.__name__}({self.start}, {self.end})"


class rbtree:
    __slots__ = ["parent", "children", "this", "is_black"]
    def __init__(self, parent, children, this, is_black):
        self.parent = parent
        self.this = this
        self.children = children
        self.is_black = is_black == True

    def __contains__(self, x):
        return self.find_before(x).this == x

    def find_after_or_equal(self, x):
        # null node whose in-order predecessor's key compares less than the new
        # x, which in turn compares less than the key of its in-order successor
        if x < self.this:
            if self.children[0]:
                return self.children[0].find_after_or_equal(x)
            else:
                return self, 0  # our left child is first in tree, we are greater
        else:
            if self.children[1]:
                return self.children[1].find_after_or_equal(x)
            else:
                return self, 1  # our right child is last in tree, we are less or equal

    def _rotate(self, old_root, child):
        # parent -> [self -> [child, other -> [otherl, otherr]], pother]
        # [child, self, otherl, other, otherr, parent, pother]
        # keep self->child in same place; swap other with self
        # parent -> [other -> [self -> [child, otherl], otherr], pother]
        # [child, self, otherl, other, otherr, parent, pother]
        i = self.children.index(child)
        new_root = self.children[1 - i] # other
        new_child = new_root.children[i] # otherl
        self.children[1 - i] = new_child
        if new_child:
            new_child.parent = self

        new_root.children[i] = self
        new_root.parent = self.parent
        old_parent = self.parent
        self.parent = new_root
        if old_parent:
            parent_i = parent.children.index(self)
            old_parent.child[parent_i] = new_root
            return old_root
        else:
            assert old_root is self
            return new_root


class range_set:
    __slots__ = ['ranges']

    def __init__(self, contents=()):
        self.ranges = set(contents)

    def add(self, r):
        to_merge = set()
        start = r.start
        end = r.end
        for rn in self.ranges:
            nr = r.merge(rn)
            if nr is r:
                pass
            elif nr is None:
                return
            else:
                to_merge.add(rn)
                r = nr
        for rn in to_merge:
            self.ranges.remove(rn)
        self.ranges.add(r)

    def __iter__(self):
        return iter(self.ranges)

    def __len__(self):
        return sum(r.end - r.start + 1 for r in self.ranges)

    def __repr__(self):
        return f"{self.__class__.__name__}({self.ranges})"

def run_for_inputs(prog, out):
    valid = range_set([range(out, out)])
    valid_old = {out}
    for instruction in reversed(prog):
        new_valid = range_set()
        for v in valid:
            new = v
            if instruction["add"]:
                new = v.add(-instruction["add"])
            if instruction["sub_from"]:
                new = v.sub_from(instruction["sub_from"])
            if instruction["ineq"] is not None:
                ineq, thresh = instruction["ineq"]
                if ineq == "<":
                    extra = new.below_only_inclusive(thresh - 1)
                    new = v.above_only_inclusive(thresh)
                elif ineq == ">":
                    extra = new.above_only_inclusive(thresh + 1)
                    new = v.below_only_inclusive(thresh)
                #print("v", v, "extra", extra, "new", new)
                if extra is not None:
                    new_valid.add(extra)
                if new is not None:
                    new_valid.add(new)
            else:
                #print("v", v, "new", new)
                new_valid.add(new)
        valid = new_valid
#        new_valid_old = set()
#        for v in valid_old:
#            new = v
#            if instruction["add"]:
#                new -= instruction["add"]
#            if instruction["sub_from"]:
#                new = instruction["sub_from"] - new
#            if instruction["ineq"] is not None:
#                ineq, thresh = instruction["ineq"]
#                if ineq == "<" and new < thresh:
#                    new_valid_old.add(new)
#                if ineq == ">" and new > thresh:
#                    new_valid_old.add(new)
#                if ineq == "<" and v >= thresh:
#                    new_valid_old.add(v)
#                if ineq == ">" and v <= thresh:
#                    new_valid_old.add(v)
#            else:
#                new_valid_old.add(new)
#        valid_old = new_valid_old
#        print(instruction, len(valid), valid, len(valid_old), sorted(valid_old)[:16])
        print(instruction, len(valid), len(valid.ranges))
    return len(valid), len(valid_old)

print("Part 2", run_for_inputs(prog, 2026))
