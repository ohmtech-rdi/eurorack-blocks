##############################################################################
#
#     test.gyp
#     Copyright (c) 2020 Raphael DINGE
#
#Tab=3########################################################################



{
   'conditions': [
      ['OS=="mac"', {
         'includes': [
            'xcode.gypi',
         ],
      }],

      ['OS=="linux"', {
         'includes': [
            'linux.gypi',
         ],
      }],
   ],

   'targets' : [
      {
         'target_name': 'test',
         'type': 'executable',

         'defines': [
            'erb_TARGET_UNIT_TEST',
            'erb_SAMPLE_RATE=48014',
            'erb_BUFFER_SIZE=16',
         ],

         'include_dirs': [
            '.',
            '../../include',
         ],

         'sources': [
            'main.cpp',
            'test.h',

            '../../include/erb/ControlConditioner.h',
            '../../include/erb/ControlConditioner.hpp',
            '../../include/erb/Parameter.h',
            '../../include/erb/Parameter.hpp',
            '../../include/erb/ParameterFormulas.h',
            '../../include/erb/SdramObject.h',
            '../../include/erb/SdramObject.hpp',
            '../../include/erb/SdramPtr.h',
            '../../include/erb/SdramPtr.hpp',
            '../../include/erb/StageCalibration.h',
            '../../include/erb/StageCalibration.hpp',
            '../../include/erb/StageChangeDetector.h',
            '../../include/erb/StageChangeDetector.hpp',
            '../../include/erb/StageDeadZone.h',
            '../../include/erb/StageDeadZone.hpp',
            '../../include/erb/StageLp1.h',
            '../../include/erb/StageLp1.hpp',
            '../../include/erb/StageLp4.h',
            '../../include/erb/StageLp4.hpp',
            '../../include/erb/StagePotTakeOver.h',
            '../../include/erb/StagePotTakeOver.hpp',
            '../../include/erb/detail/Animation.h',
            '../../include/erb/detail/Animation.hpp',
            '../../include/erb/detail/Debounce.h',
            '../../include/erb/detail/MonotonicMemoryPool.h',
            '../../include/erb/detail/MonotonicMemoryPool.hpp',
            '../../include/erb/detail/Sdram.h',
            '../../include/erb/detail/Sdram.hpp',
            '../../include/erb/dsp/Biquad2x.h',
            '../../include/erb/dsp/Biquad2x.hpp',
            '../../include/erb/dsp/OnePole.h',
            '../../include/erb/dsp/OnePole.hpp',
            '../../include/erb/dsp/TransSZBilin.h',
            '../../include/erb/dsp/TransSZBilin.hpp',

            '../../src/detail/Animation.cpp',
            '../../src/detail/Debounce.cpp',
            '../../src/detail/Sdram.cpp',

            'TestAnimation.cpp',
            'TestAnimation.h',
            'TestDebounce.cpp',
            'TestDebounce.h',
            'TestParameter.cpp',
            'TestParameter.h',
            'TestSdramPtr.cpp',
            'TestSdramPtr.h',
         ],

         'ldflags': [
            '-pthread',
         ],
      },
   ],
}
