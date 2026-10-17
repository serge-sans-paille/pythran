from pythran.typing import Dict, List
from pythran.tests import TestFromDir, TestEnv
from pythran.config import cfg

import os
import numpy as np
import platform

try:
    import sortedcontainers

    class TestSortedContainersSortedDict(TestEnv):

        def test_create_sorteddict_from_dict(self):
            code = '''
            def sorteddict_from_dict(d):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                return list(sd)'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          sorteddict_from_dict=[Dict[int, str]])

        def test_sorteddict_getitem(self):
            code = '''
            def sorteddict_getitem(d, i):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                return sd[3], sd[i]'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          1,
                          sorteddict_getitem=[Dict[int, str], int])

        def test_sorteddict_setitem(self):
            code = '''
            def sorteddict_setitem(d, i):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                sd[5] = '5'
                sd[i] = 'i'
                return list(sd)'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          1,
                          sorteddict_setitem=[Dict[int, str], int])

        def test_sorteddict_len(self):
            code = '''
            def sorteddict_len(d):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                return len(sd)'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          sorteddict_len=[Dict[int, str]])

        def test_sorteddict_setdefault(self):
            code = '''
            def sorteddict_setdefault(d):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                sd.setdefault(5, "5")
                sd.setdefault(3, "8")
                return list(sd)'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          sorteddict_setdefault=[Dict[int, str]])

        def test_sorteddict_update(self):
            code = '''
            def sorteddict_update(d):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                sd.update({5: "5"})
                sd.update({3: "8"})
                return list(sd), sd[3]'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          sorteddict_update=[Dict[int, str]])

        def test_sorteddict_clear(self):
            code = '''
            def sorteddict_clear(d):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                return list(sd), sd.clear(), list(sd)'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          sorteddict_clear=[Dict[int, str]])

        def test_sorteddict_pop(self):
            code = '''
            def sorteddict_pop(d):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                return sd.pop(3), sd.pop(5, "5")'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          sorteddict_pop=[Dict[int, str]])

        def test_sorteddict_popitem(self):
            code = '''
            def sorteddict_popitem(d):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                return sd.popitem(), sd.popitem(0)'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          sorteddict_popitem=[Dict[int, str]])

        def test_sorteddict_contains(self):
            code = '''
            def sorteddict_contains(d, i):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                return 3 in sd, i in sd, 5 in sd'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          7,
                          sorteddict_contains=[Dict[int, str], int])

        def test_sorteddict_get(self):
            code = '''
            def sorteddict_get(d, i):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                return sd.get(3), sd.get(i), sd.get(5, "5")'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          7,
                          sorteddict_get=[Dict[int, str], int])

        def test_sorteddict_peekitem(self):
            code = '''
            def sorteddict_peekitem(d):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                return sd.peekitem(), sd.peekitem(0)'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          sorteddict_peekitem=[Dict[int, str]])

        def test_sorteddict_keys(self):
            code = '''
            def sorteddict_keys(d):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                return list(sd.keys())'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          sorteddict_keys=[Dict[int, str]])

        def test_sorteddict_values(self):
            code = '''
            def sorteddict_values(d):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                return list(sd.values())'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          sorteddict_values=[Dict[int, str]])

        def test_sorteddict_items(self):
            code = '''
            def sorteddict_items(d):
                from sortedcontainers import SortedDict
                sd = SortedDict(d)
                return list(sd.items())'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          sorteddict_items=[Dict[int, str]])

        def test_sorteddict_copy(self):
            code = '''
            def sorteddict_copy(d):
                from sortedcontainers import SortedDict
                sd0 = SortedDict(d)
                sd1 = sd0.copy()
                sd0[0] = "0"
                return list(sd0.items()), list(sd1.items())'''
            self.run_test(code,
                          {3:"3", 1:"1", 2:"2"},
                          sorteddict_copy=[Dict[int, str]])

        def test_sorteddict_fromkeys(self):
            code = '''
            def sorteddict_fromkeys(k):
                from sortedcontainers import SortedDict
                sd0 = SortedDict.fromkeys(k)
                sd1 = SortedDict.fromkeys(k, 1)
                return list(sd0.items()), list(sd1.items())'''
            self.run_test(code,
                          [1,2,3],
                          sorteddict_fromkeys=[List[int]])

    class TestSortedContainersSortedList(TestEnv):

        def test_create_sortedlist_from_list(self):
            code = '''
            def sortedlist_from_list(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                return list(sl)'''
            self.run_test(code, [3, 1, 2], sortedlist_from_list=[List[int]])

        def test_create_sortedlist_from_staticlist(self):
            code = '''
            def sortedlist_from_staticlist(e):
                from sortedcontainers import SortedList
                sl = SortedList([e, 5, 3])
                return list(sl)'''
            self.run_test(code, 8, sortedlist_from_staticlist=[int])

        def test_sortedlist_mul(self):
            code = '''
            def sortedlist_mul(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                return list(sl * 3)'''
            self.run_test(code, [3, 1, 2], sortedlist_mul=[List[int]])

        def test_sortedlist_imul(self):
            code = '''
            def sortedlist_imul(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                sl *= 3
                return list(sl)'''
            self.run_test(code, [3, 1, 2], sortedlist_imul=[List[int]])

        def test_sortedlist_add(self):
            code = '''
            def sortedlist_add(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                sl.add(8)
                return list(sl)'''
            self.run_test(code, [3, 1, 2], sortedlist_add=[List[int]])

        def test_sortedlist_update(self):
            code = '''
            def sortedlist_update(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                sl.update([8, 1, 4])
                sl.update(SortedList([8, 1, 4]))
                return list(sl)'''
            self.run_test(code, [3, 1, 2], sortedlist_update=[List[int]])

        def test_sortedlist_add_op(self):
            code = '''
            def sortedlist_add_op(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                return list(sl + [3])'''
            self.run_test(code, [3, 1, 2], sortedlist_add_op=[List[int]])

        def test_sortedlist_iadd(self):
            code = '''
            def sortedlist_iadd(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                sl += [3,4]
                return list(sl)'''
            self.run_test(code, [3, 1, 2], sortedlist_iadd=[List[int]])

        def test_sortedlist_clear(self):
            code = '''
            def sortedlist_clear(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                sl.clear()
                return list(sl)'''
            self.run_test(code, [3, 1, 2], sortedlist_clear=[List[int]])

        def test_sortedlist_discard(self):
            code = '''
            def sortedlist_discard(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                sl.discard(1)
                return list(sl)'''
            self.run_test(code, [3, 1, 2, 1], sortedlist_discard=[List[int]])

        def test_sortedlist_remove(self):
            code = '''
            def sortedlist_remove(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                sl.remove(1)
                sl.remove(1)
                try:
                    sl.remove(1)
                except ValueError:
                    pass
                return list(sl)'''
            self.run_test(code, [3, 1, 2, 1], sortedlist_remove=[List[int]])

        def test_sortedlist_pop(self):
            code = '''
            def sortedlist_pop(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                v1 = sl.pop(1)
                vl = sl.pop()
                vn = sl.pop(-2)
                try:
                    sl.pop(10)
                except IndexError:
                    pass
                return list(sl), v1, vl, vn'''
            self.run_test(code, [3, 1, 2, 1, 4, 5, 9, 0], sortedlist_pop=[List[int]])

        def test_sortedlist_bisect_left(self):
            code = '''
            def sortedlist_bisect_left(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                return sl.bisect_left(1), sl.bisect_left(-4), sl.bisect_left(18), sl.bisect_left(9)'''
            self.run_test(code, [3, 1, 2, 1, 4, 5, 9, 0], sortedlist_bisect_left=[List[int]])

        def test_sortedlist_bisect_right(self):
            code = '''
            def sortedlist_bisect_right(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                return sl.bisect_right(1), sl.bisect_right(-4), sl.bisect_right(18), sl.bisect_right(9)'''
            self.run_test(code, [3, 1, 2, 1, 4, 5, 9, 0],
                          sortedlist_bisect_right=[List[int]])

        def test_sortedlist_count(self):
            code = '''
            def sortedlist_count(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                return sl.count(1), sl.count(-4), SortedList.count(sl, 18), sl.count(9)'''
            self.run_test(code, [3, 1, 2, 1, 4, 5, 9, 0],
                          sortedlist_count=[List[int]])

        def test_sortedlist_index(self):
            code = '''
            def sortedlist_index(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                s1 = sl.index(1)
                sn = sl.index(4, 3)
                sL = sl.index(4, 3, 12)
                try: so = sl.index(18)
                except ValueError: so = None
                return s1, sn, so, SortedList.index(sl, 9)'''
            self.run_test(code, [3, 1, 2, 1, 4, 5, 9, 0],
                          sortedlist_index=[List[int]])

        def test_sortedlist_contains(self):
            code = '''
            def sortedlist_contains(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                return 1 in sl, 12 in sl'''
            self.run_test(code, [3, 1, 2, 1, 4, 5, 9, 0],
                          sortedlist_contains=[List[int]])

        def test_sortedlist_getitem(self):
            code = '''
            def sortedlist_getitem(l, i):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                return sl[1], sl[-1], sl[1:3], sl[i]'''
            self.run_test(code, [3, 1, 2, 1, 4, 5, 9, 0], 4,
                          sortedlist_getitem=[List[int], int])

        def test_sortedlist_iter(self):
            code = '''
            def sortedlist_iter(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                return [i**2 for i in sl]'''
            self.run_test(code, [3, 1, 2, 1, 4, 5, 9, 0],
                          sortedlist_iter=[List[int]])

        def test_sortedlist_reversed(self):
            code = '''
            def sortedlist_reversed(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                return list(reversed(sl))'''
            self.run_test(code, [3, 1, 2, 1, 4, 5, 9, 0],
                          sortedlist_reversed=[List[int]])

        def test_sortedlist_len(self):
            code = '''
            def sortedlist_len(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                return len(sl)'''
            self.run_test(code, [3, 1, 2, 1, 4, 5, 9, 0],
                          sortedlist_len=[List[int]])

        def test_sortedlist_copy(self):
            code = '''
            def sortedlist_copy(l):
                from sortedcontainers import SortedList
                sl = SortedList(l)
                slc = sl.copy()
                sl.pop()
                slp = SortedList.copy(sl)
                return list(sl), list(slc), list(slp)'''
            self.run_test(code, [3, 1, 2, 1, 4, 5, 9, 0],
                          sortedlist_copy=[List[int]])

    class TestSortedContainersSortedSet(TestEnv):

        def test_create_sortedset_from_list(self):
            code = '''
            def sortedset_from_list(l):
                from sortedcontainers import SortedSet
                ss = SortedSet(l)
                return list(ss)'''
            self.run_test(code, [3, 1, 2], sortedset_from_list=[List[int]])

        def test_sortedset_contains(self):
            code = '''
            def sortedset_contains(l, i):
                from sortedcontainers import SortedSet
                ss = SortedSet(l)
                return 1 in ss, i in ss, 5 in ss'''
            self.run_test(code, [3, 1, 2], 8, sortedset_contains=[List[int], int])

        def test_sortedset_iter(self):
            code = '''
            def sortedset_iter(l):
                from sortedcontainers import SortedSet
                ss = SortedSet(l)
                return sum(x for x in ss)'''
            self.run_test(code, [3, 1, 2], sortedset_iter=[List[int]])

        def test_sortedset_len(self):
            code = '''
            def sortedset_len(l):
                from sortedcontainers import SortedSet
                ss = SortedSet(l)
                return len(ss)'''
            self.run_test(code, [3, 1, 2], sortedset_len=[List[int]])

        def test_sortedset_add(self):
            code = '''
            def sortedset_add(l, i):
                from sortedcontainers import SortedSet
                ss = SortedSet(l)
                return ss.add(i), ss.add(0), ss.add(1), list(ss)'''
            self.run_test(code, [3, 1, 2], 9, sortedset_add=[List[int], int])

        def test_sortedset_discard(self):
            code = '''
            def sortedset_discard(l, i):
                from sortedcontainers import SortedSet
                ss = SortedSet(l)
                return ss.discard(i), ss.discard(0), ss.discard(1), list(ss)'''
            self.run_test(code, [3, 1, 2], 3, sortedset_discard=[List[int], int])

        def test_sortedset_clear(self):
            code = '''
            def sortedset_clear(l):
                from sortedcontainers import SortedSet
                ss = SortedSet(l)
                return ss.clear(), list(ss)'''
            self.run_test(code, [3, 1, 2], sortedset_clear=[List[int]])

        def test_sortedset_pop(self):
            code = '''
            def sortedset_pop(l, i):
                from sortedcontainers import SortedSet
                ss = SortedSet(l)
                return ss.pop(), ss.pop(i), ss.pop(0), list(ss)'''
            self.run_test(code, [3, 1, 2], 0, sortedset_pop=[List[int], int])

        def test_sortedset_remove(self):
            code = '''
            def sortedset_remove(l, i):
                from sortedcontainers import SortedSet
                ss = SortedSet(l)
                ss.remove(3), ss.remove(i)
                return list(ss)'''
            self.run_test(code, [3, 1, 2], 2, sortedset_remove=[List[int], int])

        def test_sortedset_difference(self):
            code = '''
            def sortedset_difference(l, i):
                from sortedcontainers import SortedSet
                ss0 = SortedSet(l)
                ss1 = ss0.copy()
                ss0.add(7)
                ss1.add(i)
                return list(ss0.difference(ss0))'''
            self.run_test(code, [3, 1, 2], 5, sortedset_difference=[List[int], int])

        def test_sortedset_difference_update(self):
            code = '''
            def sortedset_difference_update(l, i):
                from sortedcontainers import SortedSet
                ss0 = SortedSet(l)
                ss1 = ss0.copy()
                ss0.add(7)
                ss1.add(i)
                ss1.difference_update(ss0)
                return list(ss0), list(ss1)'''
            self.run_test(code, [3, 1, 2], 5, sortedset_difference_update=[List[int], int])

        def test_sortedset_intersection(self):
            code = '''
            def sortedset_intersection(l, i):
                from sortedcontainers import SortedSet
                ss0 = SortedSet(l)
                ss1 = ss0.copy()
                ss0.add(7)
                ss1.add(i)
                return list(ss0.intersection(ss0))'''
            self.run_test(code, [3, 1, 2], 5, sortedset_intersection=[List[int], int])

        def test_sortedset_intersection_update(self):
            code = '''
            def sortedset_intersection_update(l, i):
                from sortedcontainers import SortedSet
                ss0 = SortedSet(l)
                ss1 = ss0.copy()
                ss0.add(7)
                ss1.add(i)
                ss1.intersection_update(ss0)
                return list(ss0), list(ss1)'''
            self.run_test(code, [3, 1, 2], 5, sortedset_intersection_update=[List[int], int])

        def test_sortedset_symmetric_difference(self):
            code = '''
            def sortedset_symmetric_difference(l, i):
                from sortedcontainers import SortedSet
                ss0 = SortedSet(l)
                ss1 = ss0.copy()
                ss0.add(7)
                ss1.add(i)
                return list(ss0.symmetric_difference(ss0))'''
            self.run_test(code, [3, 1, 2], 5, sortedset_symmetric_difference=[List[int], int])

        def test_sortedset_symmetric_difference_update(self):
            code = '''
            def sortedset_symmetric_difference_update(l, i):
                from sortedcontainers import SortedSet
                ss0 = SortedSet(l)
                ss1 = ss0.copy()
                ss0.add(7)
                ss1.add(i)
                ss1.symmetric_difference_update(ss0)
                return list(ss0), list(ss1)'''
            self.run_test(code, [3, 1, 2], 5, sortedset_symmetric_difference_update=[List[int], int])

        def test_sortedset_union(self):
            code = '''
            def sortedset_union(l, i):
                from sortedcontainers import SortedSet
                ss0 = SortedSet(l)
                ss1 = ss0.copy()
                ss0.add(7)
                ss1.add(i)
                return list(ss0.union(ss0))'''
            self.run_test(code, [3, 1, 2], 5, sortedset_union=[List[int], int])

        def test_sortedset_update(self):
            code = '''
            def sortedset_update(l, i):
                from sortedcontainers import SortedSet
                ss0 = SortedSet(l)
                ss1 = ss0.copy()
                ss0.add(7)
                ss1.add(i)
                ss0.update(ss0)
                return list(ss0)'''
            self.run_test(code, [3, 1, 2], 5, sortedset_update=[List[int], int])

        def test_sortedset_copy(self):
            code = '''
            def sortedset_copy(l, i):
                from sortedcontainers import SortedSet
                ss0 = SortedSet(l)
                ss1 = ss0.copy()
                ss0.remove(3)
                ss1.remove(i)
                return list(ss0), list(ss1)'''
            self.run_test(code, [3, 1, 2], 1, sortedset_copy=[List[int], int])

        def test_sortedset_count(self):
            code = '''
            def sortedset_count(l, i):
                from sortedcontainers import SortedSet
                ss = SortedSet(l)
                return ss.count(3), ss.count(i)'''
            self.run_test(code, [3, 1, 2, 2], 2, sortedset_count=[List[int], int])


except ImportError:
    pass
