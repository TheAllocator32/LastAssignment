## OCTaNe
*Octopod Contact-based Terrain-adaptive Navigation engine*

**Revision 0.1 beta**

Or in plain english: Terrain-aware spider character controller.
Internally also called *SacredAlgorithm™*

is the main character controller for the protagonist in *Last Assignment*

Here I will explain how I thought this to work out and what to expect

#### Pass 1 - Direction
This is pretty straightforward

Input: direction, speed
Output: leftSpeed, rightSpeed

- From those 2 inputs we calculate the individual leg row speed like this
  - forward = local Z
  - turn = local X
  - left legs => forward + turn
  - right legs => forward - turn
- But as the vector is world space (simply mapped to controller/keyboard) we do:
```cpp
 btVector3 localDirection =
 basis.transpose() * direction;
 
localDirection.normalize();

float forward = localDirection.z();
float turn    = localDirection.x();

leftSpeed  = forward + turn;
rightSpeed = forward - turn;

float scale = std::max({ 1.0f, std::abs(leftSpeed), std::abs(rightSpeed) });

leftSpeed  *= speed / scale;
rightSpeed *= speed / scale;
```
- Now we have speed for the individual rows
- So far, this was one of the easiest part :/

#### Pass 2 - Stability check
Checks the leg positions (and their existence) to check if the spider stands stable or is about to fall over
- INFO: I will put a handdrawn sheet explaining the concept here.

Input: leg positions and states, rotation
Output: stability (normalized between 0 and 1) representing the relative stability (0 is completely horrible and 1 means perfect stability. Both values will probably never be reached)

#### Pass 3 - Decide movement strategy
The core is pretty simple, but we will extend it with some edge cases

Input: speed, stability
Changes: leftSpeed, rightSpeed
Output: movement strategy

- Usually we have 3 different spider movement strategies:
|  Strategy |  Legs active |  Legs holding body |  Benefits |
|---|---|---|---|
|  Alternating Tetrapod |  4 |  4 |  fast |
|  Paired/Ripple |  2 |  6 |  sweet spot between speed and stability |
|  Metachronal Wave |  1 |  7 |  slow, very stable |
- Now to select a suitable strategy we first have to take the speed into account:
|  Range |  Strategy |
|---|---|
|  0% - 14.3% |  Wave |
|  0% - 33.3% |  Paired |
|  33.3% - 100% |  Tetrapod |

- This values result from the assumption that legs may maximally move at the speed of Tetrapod + 100%, so in Wave mode we reach 14.3% of the speed with the same maximal leg speed. (Pardon, I'm not even sure if this is correct english :/)
- Now we need to check which legs are actually available (and not broken) and then quickly exclude unavailable strategies
|  Strategy |  Required number of legs |
|---|---|
|  Tetrapod |  8 |
|  Paired |  6 |
|  Wave |  4 |

- After selecting a suitable strategy, we have to adjust the left/rightSpeed because else we get *slow speed * slow strategy* vs *high speed * fast strategy* which would make the actual speed scale almost quadratic
| Strategy  | Compensation factor  |
|---|---|
| Tetrapod  | 1  |
|  Paired |  3 |
|  Wave |  7 |
- The previous selection and limiting makes sure, we don't reach the Tetrapod speed on Wave :/
