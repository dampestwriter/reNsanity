#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/math.h"
#include "game/volumes.h"

class Stream;

struct CollisionHull
{
    u16 vertexCount;
    u16 edgeCount;
    u16 planeCount;
    u16 edgeDirectionCount;
    u16 faceNormalCount;
    u16 planesOffset;
    u16 edgeDirectionsOffset;
    u16 faceNormalsOffset;
    u16 faceOffsetsOffset;
    u16 facesOffset;
    u16 edgesOffset;
    s16 surface;
    u32 blobSize;
    u8* blob;
};
CHECK_OFFSET(CollisionHull, surface, 0x16);
CHECK_SIZE(CollisionHull, 0x20);

constexpr s32 MostHullPoints = 64;
constexpr s32 MostHullFaces = 64;
constexpr s32 MostFaceCorners = 24;
constexpr s32 MostHullEdges = 72;

struct HullBuildCounts
{
    s32 faces;
    s32 edgeDirections;
    s32 faceNormals;
    s32 edges;
};

extern "C"
{
    CollisionHull* HullConstruct(CollisionHull* hull) RETAIL(InitHull);
    void HullDestroy(CollisionHull* hull, u32 flags) RETAIL(FUN_00200590);
    void* HullCopy(CollisionHull* hull, const CollisionHull* source) RETAIL(FUN_002005e0);
    void ReadModelCollisionData(CollisionHull* hull, Stream* stream);
    Vector4* HullVertex(const CollisionHull* hull, s32 index) RETAIL(FUN_00201050);
    Vector4* HullPlane(const CollisionHull* hull, s32 index) RETAIL(FUN_00201060);
    Vector4* HullEdgeDirections(const CollisionHull* hull) RETAIL(FUN_00201078);
    Vector4* HullFaceNormals(const CollisionHull* hull) RETAIL(FUN_00201088);
    void GetBbox(const Vector4* points, s32 count, Box* box, const Matrix4x4* matrix);
    void PointsBox(const Vector4* points, s32 count, Box* box) RETAIL(FUN_00201bb8);
    void GetHullBounds(const CollisionHull* hull, const Matrix4x4* matrix, BoundingVolume* volume);
    void GetHullBoundingBox(const CollisionHull* hull, const Matrix4x4* matrix, Box* box);
    void HullBox(const CollisionHull* hull, Box* box) RETAIL(GetBBFromModelColData);
    bool IsPointInsideHull(const CollisionHull* hull, const Vector4* point);
    bool IsPointInsideHullAt(const CollisionHull* hull, const Vector4* point, const Matrix4x4* matrix) RETAIL(FUN_00200d28);
    void TransformHull(CollisionHull* hull, const Matrix4x4* matrix) RETAIL(FUN_002009d8);
    void HullSupportPoint(const CollisionHull* hull, const Matrix4x4* matrix, const Vector4* direction, Vector4* out)
        RETAIL(FUN_00200dd8);
    void HullSupportEdge(const CollisionHull* hull, const Matrix4x4* matrix, const Vector4* direction, Vector4* start, Vector4* end)
        RETAIL(FUN_00200ec0);
    s32 HullSideOfPlane(const CollisionHull* hull, const Matrix4x4* matrix, const Vector4* plane) RETAIL(FUN_00200b70);

    u32 HullsSeparatedAlongAxis(const CollisionHull* hull, const Vector4* axis, const Vector4* points, s32 count, f32* depth);
    u32 HullsIntersect(const CollisionHull* hull, const CollisionHull* other, const Matrix4x4* matrix);
    u8 HullsTouch(const CollisionHull* hull, const Matrix4x4* matrix, const CollisionHull* other, const Matrix4x4* otherMatrix)
        RETAIL(FUN_00200b00);
    u32 HullRayCast(const CollisionHull* hull, const Matrix4x4* matrix, const Vector4* start, const Vector4* end, f32* share,
                    void* hit) RETAIL(FUN_001fcc00);

    extern s32 g_HullBuilderPointCount RETAIL(HullBuilderPointCount);
    extern HullBuildCounts g_HullBuilderCounts RETAIL(HullBuilderCounts);
    extern u8 g_HullBuilding RETAIL(D_0030A058);
    extern Vector4 g_HullBuilderPoints[MostHullPoints] RETAIL(HullBuilderPoints);
    extern Vector4 g_HullBuilderPlanes[MostHullFaces] RETAIL(HullBuilderPlanes);
    extern Vector4 g_HullBuilderEdgeDirections[MostHullEdges] RETAIL(HullBuilderEdgeDirections);
    extern Vector4 g_HullBuilderFaceNormals[MostHullFaces] RETAIL(HullBuilderFaceNormals);
    extern u8 g_HullBuilderFaceSizes[MostHullFaces] RETAIL(HullBuilderFaceSizes);
    extern u8 g_HullBuilderFaces[MostHullFaces][MostFaceCorners] RETAIL(HullBuilderFaces);
    extern u8 g_HullBuilderEdges[MostHullEdges][2] RETAIL(HullBuilderEdges);
    void BeginHullBuild() RETAIL(FUN_00200690);
    void EndHullPoints() RETAIL(FUN_002006b0);
    u32 FinishHullBuild(CollisionHull* hull) RETAIL(FUN_002006b8);
    u8 AddHullPoint(const Vector4* point) RETAIL(FUN_00200710);
    void AddHullFace(const u8* points, s32 count) RETAIL(FUN_00200848);
    void AddHullTriangleFace(u8 first, u8 second, u8 third) RETAIL(FUN_002007d0);
    void AddHullQuadFace(u8 first, u8 second, u8 third, u8 fourth) RETAIL(FUN_00200808);
    void AddHullTriangle(const Vector4* first, const Vector4* second, const Vector4* third);
    void AddHullQuad(const Vector4* first, const Vector4* second, const Vector4* third, const Vector4* fourth);
    u32 CollectHullEdges();
    u32 CollectHullEdgeDirections();
    u32 CollectHullPlanesAndNormals();
    u32 PackBuiltHull(CollisionHull* hull);
    u32 SphereInPlanes(f32 radius, const CollisionHull* hull, const Vector4* centre, const Vector4* planes, const Vector4* vertices,
                       Vector4* push) RETAIL_N32(FUN_001fcfa8);
    u32 SphereInHull(f32 radius, const CollisionHull* hull, const Vector4* centre, Vector4* push) RETAIL_N32(FUN_00201020);
    u32 EllipsoidTouchesHull(const CollisionHull* hull, const Matrix4x4* matrix, const Vector4* radii, const Matrix4x4* hullMatrix,
                             Vector4* push, Vector4* normal) RETAIL(FUN_001fd908);
    void BuildBoxHull(CollisionHull* hull, const Vector4* min, const Vector4* max);
    u32 BuildTriangleHull(CollisionHull* hull, const Vector4* triangle);
    u32 BuildPyramidHull(CollisionHull* hull, const Vector4* points);
    void InitHullBuilderStatics(s32 initialise, s32 priority) RETAIL(FUN_001ff110);
    void HullStaticInit() RETAIL(FUN_00201b70);
}

struct BoxHullCache
{
    static constexpr s32 Capacity = 8;

    Box boxes[Capacity];
    CollisionHull* hulls[Capacity];
    s32 count;
};
CHECK_OFFSET(BoxHullCache, hulls, 0x100);
CHECK_OFFSET(BoxHullCache, count, 0x120);
CHECK_SIZE(BoxHullCache, 0x130);

extern "C"
{
    extern BoxHullCache* g_BoxHullCache RETAIL(D_0030A05C);
    BoxHullCache* ConstructBoxHullCache(BoxHullCache* cache) RETAIL(FUN_00201168);
    CollisionHull* BoxHullOf(BoxHullCache* cache, const Vector4* min, const Vector4* max) RETAIL(FUN_001fdc30);
}
