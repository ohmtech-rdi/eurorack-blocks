##############################################################################
#
#     write.py
#     Copyright (c) 2026 Raphael DINGE
#
#Tab=3########################################################################



import os



"""
==============================================================================
Name : write_if_changed
Description :
   Write 'content' to the file at 'path', unless file has already 'content'
==============================================================================
"""

def write_if_changed (path, content):
   if os.path.exists (path):
      with open (path, 'r', encoding='utf-8') as file:
         if file.read () == content:
            return

   with open (path, 'w', encoding='utf-8') as file:
      file.write (content)
