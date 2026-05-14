from ml.src.preprocessing.design_filter import FilterSpec, design_butter_sos


def test_design_butter_sos():
    spec = FilterSpec()
    sos = design_butter_sos(spec)
    # Should be 2nd-order-section array
    assert sos.shape[1] == 6
