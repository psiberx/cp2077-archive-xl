#pragma once

namespace Red
{
struct PackedQuaternion
{
    static float UnpackFloat(uint16_t aValue)
    {
        return std::bit_cast<float16_t>(aValue);
    }

    operator Quaternion() const noexcept
    {
        return {
            UnpackFloat(data[0]),
            UnpackFloat(data[1]),
            UnpackFloat(data[2]),
            UnpackFloat(data[3]),
        };
    }

    uint16_t data[4];
};
RED4EXT_ASSERT_SIZE(PackedQuaternion, 0x8);

struct FoliageBucket
{
    uint32_t offset;
    uint32_t count;
};
RED4EXT_ASSERT_SIZE(PackedQuaternion, 0x8);

struct FoliageBufferAccessor
{
    FoliageBufferAccessor(const Handle<worldFoliageCompiledResource>& aResource)
    {
        auto bufferBegin = aResource->dataBuffer.buffer.data;

        instanceCount = aResource->populationCount;
        bucketCount = aResource->bucketCount;

        positionData = {std::bit_cast<Vector3*>(bufferBegin), instanceCount};
        scaleData = {std::bit_cast<float*>(positionData.end()), instanceCount};
        orientationData = {std::bit_cast<PackedQuaternion*>(scaleData.end()), instanceCount};
    }

    inline Vector3 GetPosition(size_t aIndex)
    {
        return positionData[aIndex];
    }

    inline float GetScale(size_t aIndex)
    {
        return scaleData[aIndex];
    }

    inline Quaternion GetOrientation(size_t aIndex)
    {
        return orientationData[aIndex];
    }

    inline FoliageBucket GetBucket(size_t aIndex)
    {
        return bucketData[aIndex];
    }

    uint32_t instanceCount;
    Span<Vector3> positionData;
    Span<float> scaleData;
    Span<PackedQuaternion> orientationData;

    uint32_t bucketCount;
    Span<FoliageBucket> bucketData;
};
}
