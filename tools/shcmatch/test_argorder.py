import unittest
import argorder as a

DRAFT = '''void f(short *p, float x, float y);
void g(int a, int b);
void h(CAR *c)
{
    f(&c->a[1], k(1, 2) - 1.0f, c->y);
}
'''


class ArgOrder(unittest.TestCase):
    def test_finds_only_mixed_prototypes(self):
        self.assertEqual(a.callees(DRAFT), {"f": ["short *p", "float x", "float y"]})

    def test_order_inside_a_kind_never_changes(self):
        self.assertEqual(set(a.orders(["short *p", "float x", "float y"])), {(0, 1, 2), (1, 0, 2), (1, 2, 0)})

    def test_float_pointer_is_not_a_float(self):
        self.assertFalse(a.is_float("float *p")); self.assertTrue(a.is_float("const float x")); self.assertFalse(a.is_float("float m[4]"))

    def test_reorders_prototype_and_nested_call(self):
        t = a.reorder(DRAFT, "f", (1, 2, 0))
        self.assertIn("void f(float x, float y, short *p);", t)
        self.assertIn("f(k(1, 2) - 1.0f, c->y, &c->a[1]);", t)

    def test_calls_in_comments_are_ignored(self):
        t = a.blank("void f(int a, float b); /* f( is\n   never f(p) */\nf(1, 2.0f);\n")
        self.assertEqual(t.count("\n"), 3)
        self.assertIn("f(2.0f, 1);", a.reorder(t, "f", (1, 0)))

    def test_refuses_other_argument_count(self):
        self.assertIsNone(a.reorder("void f(int a, float b);\nx = f(1);\n", "f", (1, 0)))


if __name__ == "__main__": unittest.main()
