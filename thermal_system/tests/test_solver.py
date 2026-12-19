import pytest
import thermal_engine


# Verify the one-step stencil and conservation of mean temperature.
def test_diffusion():
    result = thermal_engine.solve(
        [1] * 9, [0, 0, 0, 0, 100, 0, 0, 0, 0], 3, 3, 1, 1, 1, 0.1, 1
    )
    assert result.temperature == pytest.approx([0, 10, 0, 10, 60, 10, 0, 10, 0])
    assert result.mean[0] == pytest.approx(result.mean[-1])


# Reject a time step that violates the explicit stability limit.
def test_unstable():
    with pytest.raises(ValueError, match='unstable'):
        thermal_engine.solve([1], [25], 1, 1, 1, 1, 1, 1, 1)


# A masked-out cell must not exchange heat with the material.
def test_insulated_mask():
    result = thermal_engine.solve([1, 0], [25, 100], 1, 2, 1, 1, 1, 0.1, 4)
    assert result.temperature == [25, 100]
