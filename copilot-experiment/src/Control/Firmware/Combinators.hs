module Control.Firmware.Combinators
  ( of_,
    startup,
    on,
    off,
    risingEdge,
    fallingEdge,
  )
where

import Language.Copilot (Bool (False, True), Stream, Typed, not, (&&), (++))

of_ :: (Typed a) => a -> Stream a
of_ a = result
  where
    result = [a] ++ result

startup :: Stream Bool
startup = [True] ++ off

on :: Stream Bool
on = of_ True

off :: Stream Bool
off = of_ False

risingEdge :: Stream Bool -> Stream Bool
risingEdge isTrue = switchedToTrue
  where
    switchedToTrue :: Stream Bool
    switchedToTrue = not wasTrue && isTrue

    wasTrue :: Stream Bool
    wasTrue = [False] ++ isTrue

fallingEdge :: Stream Bool -> Stream Bool
fallingEdge isTrue = switchedToFalse
  where
    switchedToFalse :: Stream Bool
    switchedToFalse = wasTrue && not isTrue

    wasTrue :: Stream Bool
    wasTrue = [False] ++ isTrue
