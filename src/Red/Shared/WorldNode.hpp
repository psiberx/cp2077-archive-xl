#pragma once

namespace Raw::WorldNode
{
constexpr auto GetBoundingBox = Core::RawVFunc<
    /* addr = */ 0x108,
    /* type = */ void (Red::worldNode::*)(Red::Box& aBox)>();

constexpr auto GetDynamicBoundingBox = Core::RawVFunc<
    /* addr = */ 0x110,
    /* type = */ void (Red::worldNode::*)(Red::Box& aBox)>();
}
