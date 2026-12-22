# Week21 — object and NPC definitions

Status: IN PROGRESS. Roadmap acceptance requires parameters from user data.


## Named and indexed definition payload access — 2026-11-25

Generalized the bounded native names.bin/game.bin reader with explicit expected-class validation, named and global-index lookup, anonymous records and independent class-local indices. JNI returns copied payload snapshots and leaves borrowed descriptors open. Both Huawei ABIs passed54 checks each: nine retail payload hashes/metadata, six named/indexed matches, three anonymous records and18 rejected malformed/query cases. Own fixtures cover uint32 class-index preservation and snapshot independence. Full device checks, independent Pillow comparisons, known-rule replay and30 Python tests passed; ARM64 restored.

APK SHA256:3766f8495df4d433cab0bfcbc9ac21eee7003708acc65ec642b608bb836eae37. Evidence: docs/evidence/week-021-definition-reader-{device,textures,replay,reference,summary}.json. This starts the independent reader foundation of stage21 while17/18 remain open. Payload bytes are opaque: object/NPC parameter interpretation, component binding, appearance/model resolution, activation and instance rendering remain unimplemented. No stage21 acceptance or complete-game claim; all roadmap packages through208 remain the goal.

The test reference is extracted from the exact tested APK. Retail definition payloads are not packaged in either APK; fixtures contain own data and retail hashes/metadata. Global definition ordinal and class-local index are distinct. The reader does not interpret reference triplets or infer model identifiers from byte searches.


## Strict host OBJECT field interpretation — 2026-11-25

Added tools/object_definition.py: sequential field-tag validation from prefix through complete tail, bounded reference/component sections, 20 base booleans, base scalars, 17-byte Graphic, object scalars and five tail booleans. No CRC searching/resynchronization is used. Original Transfer anchors:0x45912f,0x676be0,0x8707a0,0x67d830. Tail names were independently read at original literal addresses against the pinned executable SHA. Four-byte script fields remain raw references, and DieOffTimer remains integer bits (not float).

Reproducible audit: python tools/audit_object_definitions.py ../data ../Fable.exe --output docs/evidence/week-021-object-fields-host.json. Of2858 named OBJECT definitions,2763 parse completely;94 template/base-prefix records and one null record remain explicitly rejected. Selected fence and tavern-sign Graphic bank identifiers are7704 and4921 respectively. RenderSizeX is not assumed to be placement appearance scale. All34 Python tests pass, including every truncation, each field-tag corruption, noncanonical booleans, nonfinite floats, oversized counts and trailing bytes on own data.

This is host format work only. APK unchanged from3766f8495df4d433cab0bfcbc9ac21eee7003708acc65ec642b608bb836eae37; no new Huawei field acceptance. Native parameter interpretation, NPC fields, reference/component semantics, bank binding, activation and rendered instances remain open. Stages17/18/21 and the full roadmap through208 remain in progress.


## Native OBJECT parameters on Huawei — 2026-11-25

Ported the strict host field sequence to native/object-definition.hpp. NativeDefinitionBank now exposes bounded byte-payload and named user-file parameter access, including all scalar/boolean fields and structured Graphic. Both Huawei ABIs passed266 definition checks each, including26 malformed/query cases. All fields of the fence and tavern sign match the independent Python parser through both APIs; floating-point JSON values round-trip to identical float32 bits. Native Graphic bank identifiers are7704 and4921. This does not yet bind those identifiers to a mesh.

Full device checks, independent Pillow comparisons, known-rule replay and34 Python tests passed. ARM64 restored. APK SHA256:6ad2de56fc88c4b496b0b07815f1ced85ab798b9c262b228d12ec19392fa7e6c. Evidence: docs/evidence/week-021-object-parameters-{device,textures,replay,reference,summary}.json. Future device runs now require two parameter records and at least26 rejected cases.

Acceptance remains limited to two retail OBJECT parameter sets; the2763-record host coverage does not establish equivalent Android coverage. Unsupported95 OBJECT variants, NPC parameter interpretation, reference/component binding, model resolution, activation and instance rendering remain open. Stages17/18/21 and the full roadmap through208 remain active.


## Explicit-bank static object model metadata — 2026-11-25

Added native mesh lookup by identifier in an explicit MBANK and NativeDefinitionBank.namedStaticObjectMesh. Named user OBJECT parameters now resolve Graphic index to exact archive metadata (bank/name/id/kind/offset/length). Type5 and nonzero index are required, and only mesh kind1 is accepted. Caller selects the bank; this does not reconstruct original runtime bank dispatch or aliases. Existing name-based mesh access retains its prior behavior.

Both Huawei ABIs passed276 definition checks each,31 malformed/query cases and two retail bindings: fence7704 -> MESH_OBJECT_OAKVALE_FENCE_01 and sign4921 -> MESH_OBJECT_SHOP_SIGN_TAVERN in MBANK_ALLMESHES. Own archives verify an ID collision in another bank is ignored, duplicate selected IDs are rejected, and kind2 is rejected. Borrowed graphics descriptors remain open. Full device checks, independent Pillow, known-rule replay and34 Python tests passed; ARM64 restored. APK SHA256:8ca4688eeff6535bf6b2693a116bd34da15b3b5bc17dfcb83bbcc091a4bd5551. Evidence: docs/evidence/week-021-static-binding-{device,textures,replay,reference,summary}.json.

Host metadata inventory docs/evidence/week-021-mesh-associations-host.json covers2763 parsed named OBJECT records in explicit MBANK_ALLMESHES:2611 type5/kind1,128 type4/kind5, two type5/kind2, six type5 with no matching ID, and16 other associations. These observations do not prove original runtime dispatch. API returns metadata only; geometry/material load, automatic scene placement, activation, NPC parameters and rendered instances remain open. Stages17/18/21 and the full roadmap through208 remain active.


## Definition-linked LOD0 geometry — 2026-11-25

Added native/static-object.hpp as the shared resolver and NativeWorldBank.loadStaticObject. Definition lookup, strict OBJECT parameters and explicit-bank ID resolution now feed the exact MeshEntry into the static decoder. The new entry overload avoids a second global name lookup. Metadata-only binding uses the same resolver. A malformed own descriptor is rejected before geometry is returned. No scene state is changed by this read-only API.

Expanded independent mesh coverage from five to seven models. Fence:224 vertices/391 triangles. Tavern sign:592 vertices/1028 triangles,344 tangents. Both Huawei ABIs passed62699 mesh checks and279 definition checks each, including32 invalid requests/fixtures and two definition-linked geometry arrays exactly equal to the independently checked name path across positions, indices, UV, normals, tangents, triangle materials and report. Independent references now cover4233 normal vertices and490 retail tangents against bounded original Windows converters (66026 total short4 records including65536 own).

Full device checks, Pillow comparisons, known-rule replay and34 Python tests passed; ARM64 restored. APK SHA256:06fb60f2d6c3f9d8093baacfe8827de56510d5a44abb7e2a2e332e090b0175b9. Evidence: docs/evidence/week-021-object-geometry-{device,textures,replay,definitions-reference,meshes-reference,summary}.json. The exact tested APK supplies both reference manifests.

Geometry is decoded on CPU; no placed instances are rendered yet. Bank dispatch remains caller-selected; automatic appearance scale, NPC fields, activation, world materials/lighting and remaining definition variants remain open. Stages17/18/21 and all roadmap packages through208 remain active.


## UID-linked placed-object GLES diagnostic — 2026-11-25

Added native/placed-static-object.hpp and synchronized NativeScene.loadPlacedObject. WLD selection determines the TNG path and origin; exact UID selects the record, which determines the OBJECT definition and Graphic index, explicit-bank mesh entry and decoded LOD0. The original-tested matrix uses actual map origin, position, Up/Forward and instance scale, with caller appearance1. Scene rendering now uses this matrix; the diagnostic camera frames transformed bounds. Existing mesh/terrain loads clear placed mode. A successful CPU load commits after all lookups/decode/report creation.

Both Huawei ABIs passed57 new checks each for two explicit StartOakValeWest UIDs. Fence:391 triangles,7347 foreground pixels, CRC803a56c8. Tavern sign:1028 triangles,7091 foreground pixels, CRCa39906ea. Both matrices exactly match their original Windows observations (maximum error0 at established tolerance). Full RGBA images match after actual EGL context destruction/recreation and across ABIs. Missing-UID errors preserve the previous rendered image. All four borrowed descriptors remain open. Separate original WLD/matrix files stay outside APKs.

Full device checks, independent Pillow comparisons, known-rule replay and34 Python tests passed; ARM64 restored. APK SHA256:3e2f8719c9c3a2d5b9f5d54853232097645a8f3db8cb3b72cf53168e77e58fc7. Evidence: docs/evidence/week-018-placed-object-scene-{device,textures,replay,reference,summary}.json. Visually inspected build/placed-object-scene/placed-object-arm64.png: original fence geometry is visible with diagnostic colours. PNG remains under ignored build only.

Scope is two explicitly selected objects rendered one at a time in an offscreen GLES diagnostic. No terrain composition, multi-instance scene, original materials/lighting, automatic appearance/bank selection, section activation, gameplay or original-PC screenshot equivalence is accepted. Missing-UID preservation does not establish rollback for all GPU failures. Stages17/18/21 and the full roadmap through208 remain active.


## Terrain and selected UID in one GLES scene — 2026-11-25

Added NativeScene.loadPlacedMap using the same WLD/UID/definition/model resolver. The resolved WLD level also determines its own LEV archive path. CPU terrain and model decode complete before scene commit. Terrain vertices receive the WLD origin; model and terrain now share view/projection and the depth buffer. Existing single-object mode remains available. New placed-object visibility control leaves terrain resident and drawn.

Initial test failed because it tried the existing textured-only alpha API on an untextured model; the alpha guard was preserved and the test now uses dedicated visibility control. The failed report is retained as docs/evidence/week-018-placed-map-initial-failure.json. Only the subsequent passing APK is accepted below.

Both Huawei ABIs passed73 composed-scene checks each. West terrain submits57344 triangles; with the fence57735, with the sign58372. Hiding each selected object gives a different terrain-only image, and restoring it recovers the exact full image. Both full composed images survive actual EGL context destruction and match across ABIs: fence CRCc031ac9a, sign CRC89d1cb67. Missing UID preserves the prior composed image; original PC model matrix maximum error remains0. Single-object57 checks, full device regressions, independent Pillow, known-rule replay and34 Python tests also passed; ARM64 restored.

APK SHA256:a452f0789bba3782f1e8e1eb9ca4b87388ec44ea37fdce87a1909d711d4d044e. Evidence: docs/evidence/week-018-placed-map-{device,textures,replay,reference,summary}.json. Visually reviewed build/placed-map-scene/placed-map-arm64.png: fence and terrain visible together with diagnostic colours. PNG stays under ignored build.

This is one explicitly selected object plus terrain at a time, with an auto-framing diagnostic camera. Multiple simultaneous instances, original materials/lighting and STB triangulation, automatic appearance/bank selection, section activation, gameplay, PC image equivalence and world performance budgets remain open. Shared depth is enabled; an original-PC occlusion image comparison is not claimed. Stages17/18/21 and the complete roadmap through208 remain active.


## Multiple UID instances with shared model buffers — 2026-11-25

Added native/placed-static-batch.hpp and NativeScene.loadPlacedBatch. A single WLD/TNG map load resolves explicit UID selections; definition and mesh-ID caches retain one decoded model per unique mesh in the selected bank. Instances keep independent original-tested matrices and asset indices. The selected LEV terrain is loaded before scene commit. A dedicated GLES batch path uploads each unique asset once and reuses its buffers for ordinary per-instance draws. Context recreation rebuilds both terrain and shared asset buffers from retained CPU data. Existing scene loaders clear batch state. Implemented bounds:1–1024 unique UID selections and64MiB decoded geometry; these are code limits, not measured capacity.

Both Huawei ABIs passed86 batch checks each: two fence UIDs and one sign use two assets, three matrices exactly match original Windows observations,59154 submitted triangles/117 draw calls/1148994 unique resident buffer bytes. Shared asset indexing and byte totals are checked independently from mesh/terrain counts. Hiding/restoring the batch changes/restores the full image. Empty, duplicate, partially valid/missing UID, wrong-bank, NaN and zero-scale requests are rejected and retain the previous image. All borrowed descriptors remain open. Full image CRC680045c4 is identical between ABIs and after actual EGL destruction/recreation.

Full device regressions (including single-object and composed modes), independent Pillow comparisons, known-rule replay and34 Python tests passed; ARM64 restored. APK SHA256:d4ff63e8623e4f1b596b84a9da8afabdfedd0ac4f285927160056ee8c51022a1. Evidence: docs/evidence/week-018-placed-batch-{device,textures,replay,reference,summary}.json. Visually inspected build/placed-batch-scene/placed-batch-arm64.png; PNG stays in ignored build.

This accepts three explicit selections with shared buffers, not full-map population, hardware instanced rendering, streaming, original material/lighting or STB triangulation, section activation, automatic appearance/bank selection, gameplay or world performance budgets. Stages17/18/21 and the complete roadmap through208 remain active.
