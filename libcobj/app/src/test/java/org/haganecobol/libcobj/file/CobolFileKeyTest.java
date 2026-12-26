package org.haganecobol.libcobj.file;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertSame;

import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.junit.jupiter.api.Test;

class CobolFileKeyTest {
    @Test
    void aNewKeyHasNoFieldAndRoomForEightComponents() {
        CobolFileKey key = new CobolFileKey();
        assertNull(key.getField());
        assertEquals(0, key.getFlag());
        assertEquals(0, key.getOffset());
        assertEquals(0, key.getCountComponents());
        assertEquals(8, key.getComponent().length);
        assertEquals(8, CobolFileKey.getCobMaxKeyComponents());
    }

    @Test
    void theAttributesAreIndependent() {
        CobolFileKey key = new CobolFileKey();
        AbstractCobolField field =
                IndexedTestFile.alphanumeric(3, new CobolDataStorage(new byte[3]));
        KeyComponent[] components = {new KeyComponent(), new KeyComponent()};
        key.setField(field);
        key.setFlag(1);
        key.setOffset(20);
        key.setCountComponents(2);
        key.setComponent(components);
        assertSame(field, key.getField());
        assertEquals(1, key.getFlag());
        assertEquals(20, key.getOffset());
        assertEquals(2, key.getCountComponents());
        assertSame(components, key.getComponent());
    }
}
