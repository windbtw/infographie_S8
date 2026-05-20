/**
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include "loop.hpp"
#include "geometry.hpp"

#include <cassert>

/**
 * Compute the subdivision of the input mesh by applying one step of the Loop algorithm
 */
void loopSubdivision(const std::vector<point3d>& origVert,
                     const std::vector<face>& origMesh,
                     std::vector<point3d>& destVert,
                     std::vector<face>& destMesh,
                     std::vector<vec3d>& destNorm)
{
    destVert = origVert;
    destMesh.clear();

    EdgeList newVertices;

    for (const auto& f : origMesh)
    {
        const idxtype i1 = f.v1;
        const idxtype i2 = f.v2;
        const idxtype i3 = f.v3;

        const idxtype a = getNewVertex(edge(i1, i2), destVert, origMesh, newVertices);
        const idxtype b = getNewVertex(edge(i2, i3), destVert, origMesh, newVertices);
        const idxtype c = getNewVertex(edge(i3, i1), destVert, origMesh, newVertices);

        destMesh.push_back({i1, a, c});
        destMesh.push_back({a, i2, b});
        destMesh.push_back({c, b, i3});
        destMesh.push_back({a, b, c});
    }

    std::vector<size_t> occurrences(origVert.size(), 0);
    std::vector<point3d> tmp(origVert.size());

    for (const auto& f : origMesh)
    {
        const idxtype i1 = f.v1;
        const idxtype i2 = f.v2;
        const idxtype i3 = f.v3;

        tmp[i1] += (3.f / 16.f) * (origVert[i2] + origVert[i3]);
        occurrences[i1]++;

        tmp[i2] += (3.f / 16.f) * (origVert[i1] + origVert[i3]);
        occurrences[i2]++;

        tmp[i3] += (3.f / 16.f) * (origVert[i1] + origVert[i2]);
        occurrences[i3]++;
    }

    for (size_t i = 0; i < origVert.size(); ++i)
    {
        assert(occurrences[i] != 0);
        destVert[i] = (5.f / 8.f) * origVert[i] + tmp[i] / static_cast<float>(occurrences[i]);
    }

    destNorm.clear();
    destNorm = std::vector<vec3d>(destVert.size());

    for (const auto& f : destMesh)
    {
        const vec3d n = computeNormal(destVert[f.v1], destVert[f.v2], destVert[f.v3]);

        destNorm[f.v1] += angleAtVertex(destVert[f.v1], destVert[f.v2], destVert[f.v3]) * n;
        destNorm[f.v2] += angleAtVertex(destVert[f.v2], destVert[f.v1], destVert[f.v3]) * n;
        destNorm[f.v3] += angleAtVertex(destVert[f.v3], destVert[f.v1], destVert[f.v2]) * n;
    }

    for (auto& n : destNorm)
        n.normalize();
}

/**
 * For a given edge it returns the index of the new vertex created on its middle point.
 */
idxtype getNewVertex(const edge& e,
                     std::vector<point3d>& vertList,
                     const std::vector<face>& mesh,
                     EdgeList& newVertList)
{
    if (!newVertList.contains(e))
    {
        const idxtype newIdx = static_cast<idxtype>(vertList.size());
        newVertList.add(e, newIdx);

        point3d nvert;
        idxtype oppV1{0};
        idxtype oppV2{0};

        const bool boundary = isBoundaryEdge(e, mesh, oppV1, oppV2);

        if (!boundary)
        {
            nvert = (3.f / 8.f) * (vertList[e.first] + vertList[e.second])
                  + (1.f / 8.f) * (vertList[oppV1] + vertList[oppV2]);
        }
        else
        {
            nvert = 0.5f * (vertList[e.first] + vertList[e.second]);
        }

        vertList.push_back(nvert);
        return newIdx;
    }
    else
    {
        return newVertList.getIndex(e);
    }
}
