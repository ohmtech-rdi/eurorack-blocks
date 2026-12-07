/*****************************************************************************

      Parameter.h
      Copyright (c) 2026 Raphael DINGE

*Tab=3***********************************************************************/



#pragma once



/*\\\ INCLUDE FILES \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

#include "erb/ControlConditioner.h"
#include "erb/StagePotTakeOver.h"

#include <cstddef>
#include <tuple>
#include <type_traits>
#include <utility>



namespace erb
{



template <typename Formula, typename... Conditioners>
class Parameter
{

/*\\\ PUBLIC \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

public:
   static_assert (sizeof... (Conditioners) > 0, "a parameter needs at least one conditioner");

   inline         Parameter (Conditioners... conditioners) requires std::is_default_constructible_v <Formula>;
   inline         Parameter (Formula formula, Conditioners... conditioners);
                  ~Parameter () = default;

   // Affine must have 'factor' and 'offset' members
   template <typename... Affines>
   inline void    calibrate (const Affines &... affines);
   template <typename... Raws>
   inline void    process (const Raws &... raws);
   inline         operator float () const;

   inline bool    changed () const;
   inline void    hold (float value, StagePotTakeOver::Mode mode);
   inline void    release ();



/*\\\ PROTECTED \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

protected:



/*\\\ PRIVATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
   static constexpr bool
                  HasHold = (false || ... || Conditioners::HasHold);

   template <std::size_t... I, typename... Affines>
   inline void    calibrate_conditioners (std::index_sequence <I...>, const Affines &... affines);
   template <std::size_t... I, typename... Floats>
   inline void    process_conditioners (std::index_sequence <I...>, Floats... raws);
   template <std::size_t... I>
   inline bool    changed_conditioners (std::index_sequence <I...>) const;
   template <std::size_t... I>
   inline void    hold_conditioners (float value, StagePotTakeOver::Mode mode, std::index_sequence <I...>);
   template <std::size_t... I>
   inline void    release_conditioners (std::index_sequence <I...>);

   template <typename Conditioner>
   static inline void
                  hold_conditioner (Conditioner & conditioner, float value, StagePotTakeOver::Mode mode);
   template <typename Conditioner>
   static inline void
                  release_conditioner (Conditioner & conditioner);

   [[no_unique_address]] Formula
                  _formula;
   std::tuple <Conditioners...>
                  _conditioners;
   float          _value = 0.f;



/*\\\ FORBIDDEN MEMBER FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/

private:
                  Parameter () = delete;
                  Parameter (const Parameter & rhs) = delete;
                  Parameter (Parameter && rhs) = delete;
   Parameter &    operator = (const Parameter & rhs) = delete;
   Parameter &    operator = (Parameter && rhs) = delete;
   bool           operator == (const Parameter & rhs) const = delete;
   bool           operator != (const Parameter & rhs) const = delete;



}; // class Parameter



}  // namespace erb



#include "erb/Parameter.hpp"



/*\\\ EOF \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*/
