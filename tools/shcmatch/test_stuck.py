"""stuck.py: which kind of trouble keeps a function from matching. No compiler and no disc needed."""
import os
import re
import unittest

import stuck

END = [0x000B, 0x0009]                      # rts; nop


def kind(ours, sega):
    return stuck.sort(ours + END, sega + END).kind


class Sort(unittest.TestCase):
    def test_same_code_and_layout_is_exact(self):
        self.assertEqual(kind([0xE901], [0xE901]), 'exact')

    def test_same_code_with_a_pool_elsewhere_is_pool(self):
        # mov.l pool; bra over the pool; nop; pad; pool; mov #1,r9. Sega's pool holds one more constant.
        ours = [0xD201, 0xA003, 0x0009, 0, 0x1234, 0x5678, 0xE901]
        sega = [0xD201, 0xA005, 0x0009, 0, 0x1234, 0x5678, 0x1111, 0x2222, 0xE901]
        self.assertEqual(kind(ours, sega), 'pool')

    def test_bsr_against_jsr_is_calls(self):
        ours = [0xD202, 0x420B, 0x0009] + END + [0, 0x1234, 0x5678]
        sega = [0xB010, 0x0009] + END
        self.assertEqual(stuck.sort(ours, sega).kind, 'calls')

    def test_bra_out_of_the_function_against_jmp_is_calls(self):
        # a call in the last place: mov.l pool,r2; jmp @r2 against bra to a function 32 bytes on
        ours = [0x6843, 0xE901, 0xE802, 0xD201, 0x422B, 0x0009, 0, 0x1234, 0x5678]
        self.assertEqual(stuck.sort(ours, [0x6843, 0xE901, 0xE802, 0xA010, 0x0009]).kind, 'calls')

    def test_a_missing_call_is_not_a_file_boundary(self):
        ours = [0xE901, 0xE802, 0xE703, 0xE604]
        sega = [0xE901, 0xE802, 0xE703, 0xE604, 0xB010, 0x0009]
        self.assertEqual(kind(ours, sega), 'code')

    def test_swapped_saved_registers(self):
        # mov r4,r8; mov r5,r9 against mov r4,r9; mov r5,r8
        v = stuck.sort([0x6843, 0x6953] + END, [0x6943, 0x6853] + END)
        self.assertEqual(v.kind, 'registers')
        self.assertEqual(v.swaps, {'r8': 'r9', 'r9': 'r8'})

    def test_one_register_with_two_partners_gives_no_swap(self):
        # r8 stands for r9 in one place and for r10 in the other: no single renaming explains it
        v = stuck.sort([0x6843, 0x6853] + END, [0x6943, 0x6A53] + END)
        self.assertEqual(v.kind, 'registers')
        self.assertEqual(v.swaps, {})

    def test_a_swap_in_one_part_of_the_function(self):
        # r8 and r9 are right in the first two moves and change places in the last two
        v = stuck.sort([0x6843, 0x6953, 0x6863, 0x6973] + END, [0x6843, 0x6953, 0x6963, 0x6873] + END)
        self.assertEqual(v.swaps, {'r8': 'r9', 'r9': 'r8'})

    def test_swapped_stack_slots(self):
        # mov.l r4,@(8,r15) against @(12,r15)
        self.assertEqual(kind([0x1F42], [0x1F43]), 'stack')

    def test_slot_zero_is_a_stack_slot_too(self):
        # mov.l @r15,r4 against mov.l @(4,r15),r4
        self.assertEqual(kind([0x64F2], [0x54F1]), 'stack')

    def test_only_scratch_registers(self):
        # mov.l @r2,r3 against mov.l @r3,r2
        self.assertEqual(kind([0x6322], [0x6232]), 'scratch')

    def test_only_float_registers(self):
        self.assertEqual(kind([0xF24C], [0xF34C]), 'floats')

    def test_same_instructions_in_another_order(self):
        self.assertEqual(kind([0x6843, 0xE901], [0xE901, 0x6843]), 'order')

    def test_a_constant_kept_in_a_register_is_reuse(self):
        # mov #60,r5; mov r5,r0 against mov #60,r0
        same = [0x6843, 0x7801, 0x2842]
        self.assertEqual(kind(same + [0xE53C, 0x6053], same + [0xE03C]), 'reuse')

    def test_another_constant_or_field_is_values(self):
        self.assertEqual(kind([0xE901], [0xE902]), 'values')
        self.assertEqual(kind([0x5442], [0x5443]), 'values')

    def test_another_instruction_is_code(self):
        same = [0x6843, 0x7801, 0x2842]
        self.assertEqual(kind(same + [0x384C], same + [0x3848]), 'code')        # add against sub

    def test_mostly_different_code_is_a_draft(self):
        sega = [0x6843, 0x7801, 0x2842, 0x384C, 0x4801, 0x4800, 0x2849, 0x284B]
        self.assertEqual(kind([0xE901], sega), 'draft')

    def test_unknown_jump_table_is_a_kind_of_its_own(self):
        # its pools cannot be left out, so a list of differing instructions would be pool data
        self.assertEqual(stuck.sort([0x0423, 0x0009], [0x0423, 0x0009, 0xE901]).kind, 'table')


class Wants(unittest.TestCase):
    # variables 0 and 1 live at the same time, and so do 2 and 3
    WEBS = [('r8', {1}), ('r9', {0}), ('r8', {3}), ('r9', {2}), ('r10', {0, 1, 2, 3})]
    SWAP = {'r8': 'r9', 'r9': 'r8'}

    def test_a_swap_is_asked_for_each_pair_that_lives_together_then_for_all(self):
        self.assertEqual(stuck.wants(self.WEBS, self.SWAP),
                         [['0=r9', '1=r8'], ['2=r9', '3=r8'], ['0=r9', '1=r8', '2=r9', '3=r8']])

    def test_one_pair_is_asked_once(self):
        self.assertEqual(stuck.wants(self.WEBS[:2], self.SWAP), [['0=r9', '1=r8']])

    def test_registers_the_replay_cannot_place_give_nothing(self):
        # allocsim.py knows r4 to r14 only
        self.assertEqual(stuck.wants([('r8', set())], {'r8': 'r3'}), [])


class Trim(unittest.TestCase):
    def test_the_next_function_is_not_part_of_this_one(self):
        # a size in functions.txt can run over the next function; a `bra` to it would be followed as our own code
        self.assertEqual(stuck.trim([1, 2, 3, 4], 0x100, [0x80, 0x100, 0x104]), [1, 2])

    def test_a_function_with_room_stays_whole(self):
        self.assertEqual(stuck.trim([1, 2], 0x100, [0x100, 0x110]), [1, 2])
        self.assertEqual(stuck.trim([1, 2], 0x100, [0x100]), [1, 2])


class Answers(unittest.TestCase):
    def test_an_inexact_replay_is_called_a_guess(self):
        out = '40 webs; replay WRONG on 3:i@6\n[NOTE] hints\n1 locals; `register` now on: none\n  register w\n'
        self.assertEqual(stuck.answers(out, ''), 'GUESS, the replay is not exact here: register w')

    def test_an_exact_replay_gives_its_first_three_answers(self):
        out = '40 webs; replay exact\n4 ways; fewest other registers moved first:\n' + ''.join('  moves  %d   i priori 7 +1\n' % n for n in range(4))
        self.assertEqual(stuck.answers(out, '').count('moves'), 3)
        self.assertNotIn('GUESS', stuck.answers(out, ''))

    def test_no_answer(self):
        self.assertEqual(stuck.answers('40 webs; replay exact\n0 ways; fewest other registers moved first:\n', ''), 'nothing does it')
        self.assertEqual(stuck.answers('40 webs; replay WRONG on 1:i@2\n', 'the replay must be exact before it can answer\n'), 'the replay must be exact before it can answer')


class Kept(unittest.TestCase):
    def test_names_without_their_ends(self):
        line = '/* @unit 0C010000-0C020000 +r01 +asmfunc=one:0C010100,two,three:+0C010200 +tail=rest */\nint x;'
        self.assertEqual(stuck.kept(line), ['one', 'two', 'three'])

    def test_none(self):
        self.assertEqual(stuck.kept('/* @unit 0C010000-0C020000 */\n'), [])


class Stuck(unittest.TestCase):
    UNIT = '/* @unit 0C010000-0C020000 +asmfunc=one */'
    PARTIAL = '/* Partial, not a build unit yet: 0C010000-0C020000, options +r01. */'

    def test_a_linked_function_is_proven_whatever_its_score(self):
        self.assertFalse(stuck.is_stuck(self.UNIT, 'two', 'code'))

    def test_a_kept_function_is_listed_even_when_its_code_agrees(self):
        self.assertTrue(stuck.is_stuck(self.UNIT, 'one', 'exact'))

    def test_a_partial_file_lists_what_differs(self):
        self.assertTrue(stuck.is_stuck(self.PARTIAL, 'two', 'code'))
        self.assertFalse(stuck.is_stuck(self.PARTIAL, 'two', 'exact'))


class Solved(unittest.TestCase):
    ROWS = [('a_0c010100', 0x0C010100), ('b_0c010180', 0x0C010180)]
    UNITS = [('src/power_stone/x.c', 0x0C010100, 0x0C010180, None)]     # as ct2exact.units gives them: without kept functions

    def test_a_draft_of_a_function_that_another_file_has_solved_is_not_stuck(self):
        self.assertEqual(stuck.solved(self.ROWS, self.UNITS), {'a_0c010100': 'src/power_stone/x.c'})

    def test_nothing_is_solved_without_units(self):
        self.assertEqual(stuck.solved(self.ROWS, []), {})


class Advice(unittest.TestCase):
    def test_every_kind_has_a_next_step(self):
        for k in stuck.KINDS:
            self.assertTrue(stuck.advice(k, 'ct1', 'a.c', 'f'), k)

    def test_every_script_named_exists(self):
        for k in stuck.KINDS:
            for path in re.findall(r'[\w/-]*tools/\S+\.py', stuck.advice(k, 'ct1', 'a.c', 'f')):
                self.assertTrue(os.path.exists(os.path.join(stuck.REPO, path)), path)

    def test_blind_search_is_capped(self):
        self.assertIn('--max-compiles 200', stuck.advice('order', 'ct1', 'a.c', 'f'))


if __name__ == '__main__':
    unittest.main()
