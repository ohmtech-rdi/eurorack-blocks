/*****************************************************************************

      ControlConditioner.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include "erb/StagePotTakeOver.h"

#include <concepts>
#include <cstddef>
#include <tuple>
#include <utility>



namespace erb
{



namespace detail
{

template <typename Stage>
concept ConditioningStageWithRaw = requires (Stage & stage, float x)
{
   stage.process (x, x);
   requires std::is_convertible_v <decltype (stage.process (x, x)), float>;
};

template <typename Stage>
concept ConditioningStageWithChanged = requires (const Stage & stage)
{
   stage.changed ();
   requires std::is_convertible_v <decltype (stage.changed ()), bool>;
};

template <typename Stage>
concept ConditioningStageWithHold = requires (Stage & stage, float value, StagePotTakeOver::Mode mode)
{
   stage.hold (value, mode);
   stage.release ();
};

template <typename Stage>
concept ConditioningStageWithCalibrate = requires (Stage & stage, float factor, float offset)
{
   stage.calibrate (factor, offset);
};

}  // namespace detail



template <typename... Stages>
class ControlConditioner
{

/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

public:
   static_assert (sizeof... (Stages) > 0);

   static constexpr bool
                  HasHold = (false || ... || detail::ConditioningStageWithHold <Stages>);
   static constexpr bool
                  HasCalibrate = (false || ... || detail::ConditioningStageWithCalibrate <Stages>);

   inline         ControlConditioner (Stages... stages);
                  ControlConditioner (const ControlConditioner & rhs) = default;
                  ~ControlConditioner () = default;

   inline void    calibrate (float factor, float offset);
   inline void    process (float raw);
   inline         operator float () const;

   inline bool    changed () const;
   inline void    hold (float value, StagePotTakeOver::Mode mode);
   inline void    release ();



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

protected:



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   template <std::size_t... I>
   inline void    calibrate_stages (float factor, float offset, std::index_sequence <I...>);
   template <std::size_t... I>
   inline float   process_stages (float raw, std::index_sequence <I...>);
   template <std::size_t... I>
   inline bool    changed_stages (std::index_sequence <I...>) const;
   template <std::size_t... I>
   inline void    hold_stages (float value, StagePotTakeOver::Mode mode, std::index_sequence <I...>);
   template <std::size_t... I>
   inline void    release_stages (std::index_sequence <I...>);

   template <typename Stage>
   static inline void
                  calibrate_stage (Stage & stage, float factor, float offset);
   template <typename Stage>
   static inline float
                  process_stage (Stage & stage, float x, float raw);
   template <typename Stage>
   static inline bool
                  changed_stage (const Stage & stage);
   template <typename Stage>
   static inline void
                  hold_stage (Stage & stage, float value, StagePotTakeOver::Mode mode);
   template <typename Stage>
   static inline void
                  release_stage (Stage & stage);

   std::tuple <Stages...>
                  _stages;
   float          _value = 0.f;



/*\\\ FORBIDDEN MEMBER FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
                  ControlConditioner () = delete;
   ControlConditioner &
                  operator = (const ControlConditioner & rhs) = delete;
   ControlConditioner &
                  operator = (ControlConditioner && rhs) = delete;
   bool           operator == (const ControlConditioner & rhs) const = delete;
   bool           operator != (const ControlConditioner & rhs) const = delete;



}; // class ControlConditioner



}  // namespace erb



#include "erb/ControlConditioner.hpp"



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
