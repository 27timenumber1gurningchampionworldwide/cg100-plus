# OCR A and OCR B (MEI) Maths board support

## Included in this change

- Exposes OCR Mathematics A (H240) and OCR Mathematics B (MEI, H640) as distinct A-level Maths board choices.
- Routes the selected Maths board to its own board identity and formula-reference screen.
- Does not show the AQA formula booklet or AQA cars large data set for either OCR board.
- Documents the two specifications and their different assessment structures.

## Coverage status

This change establishes board selection and separation of board-specific material. It does **not** claim complete specification coverage. The existing Maths solver has substantial shared A-level functionality, but its methods have not all been independently checked against H240 and H640. OCR-specific pre-release data-set resources and MEI comprehension practice are not supplied by this change. Do not describe either OCR board as fully supported until those gaps have been implemented and checked.

## Checks

- Existing `cgos/tests/v200subjtest.py` contains cases for selecting and persisting OCR and OCR MEI.
- Existing board/data-set guards in `cgos/src/board.c` and `cgos/src/x_paper3.h` keep AQA-only material out of the OCR board paths.
- A full calculator/simulator build and complete test run must be reported separately; this documentation change does not assert that they passed.

## Official specifications

- [OCR Mathematics A H240](https://www.ocr.org.uk/qualifications/as-and-a-level-gce/mathematics-a-h230-h240-from-2017/specification-at-a-glance/)
- [OCR Mathematics B (MEI) H640](https://www.ocr.org.uk/qualifications/as-and-a-level-gce/mathematics-b-mei-h630-h640-from-2017/specification-at-a-glance/)
- [OCR: differences between Mathematics A and Mathematics B (MEI)](https://support.ocr.org.uk/hc/en-gb/articles/360035947572-AS-and-A-Level-Mathematics-Why-does-OCR-offer-two-specifications-and-what-is-the-difference-between-the-OCR-A-and-OCR-B-MEI-specifications)
