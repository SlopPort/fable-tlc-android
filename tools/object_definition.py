"""Strict serialized OBJECT field reader; no CRC scanning or resynchronization.

Transfer anchors in the pinned PC executable: CThingObjectDef 0x45912f,
CThingBaseDef 0x676be0, component-set 0x8707a0, graphic 0x67d830.
Reference triplets and component records remain opaque pending binding analysis.
"""
import math
import struct
from tools.make_engine_policy_fixtures import tag

BASE_BOOLEANS = ('AvailableInEditor GameStatePersisted LevelLess IsDrawable '
 'AlwaysFrameUpdate InMapSearches StartKillLocked IsLoadableGlobal '
 'CanComeBetweenCameraAndObservedThing IsVulnerableToMelee Damageable '
 'ForceNoSerialise DrawWeaponTrails DrawProjectileWeaponTrails '
 'AlwaysIncludeInObjectStrikeScans DisableOcclusionTesting DrawAfterWater '
 'ForceRenderedLastFrameOverride AddToComboMultiplierOnHit '
 'GiveHeroStatChangesOnBeingHit').split()
BASE_FIELDS = ('GroupDef RenderFadeDistance PersistenceFlags Health MinHealth '
 'MeshHeightOffset MeshHeight MeshRadius ApproxMaxMeshHeight DefaultScriptName '
 'DefaultScriptData').split()
OBJECT_FIELDS = 'RotationTime Material FloorMaterial OnDeathObject Property DieOffTimer'.split()
TAIL_BOOLEANS = 'IsFragile IsClothing IsSelfIlluminating UseHighDetailQuadTree Electrocutable'.split()
FLOAT_FIELDS = set('RenderFadeDistance Health MinHealth MeshHeightOffset MeshHeight MeshRadius ApproxMaxMeshHeight RotationTime'.split())


def parse_object(raw):
    at = 0

    def take(n):
        nonlocal at
        if n < 0 or at+n > len(raw):
            raise ValueError('Truncated OBJECT')
        result = raw[at:at+n]
        at += n
        return result

    def u32():
        return struct.unpack('<I', take(4))[0]

    def field(name):
        if u32() != tag(name):
            raise ValueError('OBJECT field order/tag mismatch: '+name)

    def boolean(name):
        field(name)
        value = take(1)[0]
        if value > 1:
            raise ValueError('Noncanonical OBJECT boolean: '+name)
        return bool(value)

    def scalar(name):
        field(name)
        bits = take(4)
        value = struct.unpack('<f' if name in FLOAT_FIELDS else '<I', bits)[0]
        if name in FLOAT_FIELDS and not math.isfinite(value):
            raise ValueError('Nonfinite OBJECT scalar: '+name)
        return value

    if len(raw) > 65536 or take(3) != b'\x01\x00\x01':
        raise ValueError('Unsupported OBJECT prefix')
    references = struct.unpack('<H', take(2))[0]
    if references > 4096:
        raise ValueError('OBJECT reference limit')
    take(references*12)
    field('Components')
    components = u32()
    if components > 4096:
        raise ValueError('OBJECT component limit')
    take(components*9)
    take(4)  # Original component-set transfer advances over this trailer.
    result = {'reference_triplets': references, 'components': components}
    result.update((name, boolean(name)) for name in BASE_BOOLEANS)
    result.update((name, scalar(name)) for name in BASE_FIELDS)
    field('Graphic')
    kind, bank, step, size, additive = struct.unpack('<IIffB', take(17))
    if additive > 1 or not math.isfinite(step) or not math.isfinite(size):
        raise ValueError('Invalid OBJECT graphic')
    result['Graphic'] = {'type': kind, 'bank_index': bank, 'anim_step': step,
                         'render_size_x': size, 'additive_alpha': bool(additive)}
    result.update((name, scalar(name)) for name in OBJECT_FIELDS)
    result.update((name, boolean(name)) for name in TAIL_BOOLEANS)
    if at != len(raw):
        raise ValueError('Trailing OBJECT bytes')
    return result

