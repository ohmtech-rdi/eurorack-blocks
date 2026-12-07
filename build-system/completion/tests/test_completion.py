#!/usr/bin/env python
#
#     test_analyser.py
#     Copyright (c) 2020 Raphael DINGE
#
#Tab=3########################################################################



import unittest

from .. import *



class TestCompletion (unittest.TestCase):

   def test_000 (self):
      reply = complete ('erbb')
      self.assertEqual (reply, ['setup', 'init', 'configure', 'build', 'monitor', 'install', 'run '])

   def test_001 (self):
      reply = complete ('erbb in')
      self.assertEqual (reply, ['init', 'install'])

   def test_002 (self):
      reply = complete ('erbb init --lang')
      self.assertEqual (reply, ['--language'])

   def test_003 (self):
      reply = complete ('erbb init --language m')
      self.assertEqual (reply, ['max'])

   def test_004 (self):
      reply = complete ('erbb init --language max --name fo')
      self.assertEqual (reply, [])

   def test_005 (self):
      reply = complete ('erbb init --name foo --lan')
      self.assertEqual (reply, ['--language'])

   def test_006 (self):
      reply = complete ('erbb init --name f')
      self.assertEqual (reply, [])

   def test_007 (self):
      reply = complete ('erbb mo')
      self.assertEqual (reply, ['monitor'])

   def test_008 (self):
      reply = complete ('erbb monitor --b')
      self.assertEqual (reply, ['--build', '--blocks'])

   def test_009 (self):
      reply = complete ('erbb monitor stream --du')
      self.assertEqual (reply, ['--duration'])

   def test_010 (self):
      reply = complete ('erbb monitor --duration 3')
      self.assertEqual (reply, [])

   def test_011 (self):
      reply = complete ('erbb configure --d')
      self.assertEqual (reply, ['--define'])

   def test_012 (self):
      reply = complete ('erbb configure --define FOO=1 --define BAR=2')
      self.assertEqual (reply, [])

   def test_013 (self):
      reply = complete ('erbb monitor cp')
      self.assertEqual (reply, ['cptc'])

   def test_014 (self):
      reply = complete ('erbb monitor cptc --c')
      self.assertEqual (reply, ['--controls'])

   def test_015 (self):
      reply = complete ('erbb monitor cptc --s')
      self.assertEqual (reply, ['--speed-khz', '--seconds'])

   def test_016 (self):
      reply = complete ('erbb monitor cptc --controls length_pot,length_cv --seconds 5 --o')
      self.assertEqual (reply, ['--out'])

   def test_017 (self):
      reply = complete ('erbb monitor cptc --out take.wav')
      self.assertEqual (reply, [])

if __name__ == '__main__':
   unittest.main ()
